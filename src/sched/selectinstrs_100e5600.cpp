// The list scheduler's choice: which ready instructions are issued in this cycle.
#include "tuple.h"      // Tuple

struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *nextDependent;      // 0: next edge from the same producer
    tagDAGEDGE *next;               // 4: next edge to the same consumer
    tagDAGNODE *node;               // 8: the producer
    tagDAGNODE *field_c;            // 0xc: the consumer
    int field_10;
    unsigned short stallCount;      // 0x14: cycles between the two
    unsigned char kind : 5;         // 0x16: 0 for a dependence that cannot be broken
};

struct tagDAGNODE {
    int field_0;
    int field_4;
    tagDAGEDGE *successors;         // 8: the edges to the instructions this one waits for
    tagDAGEDGE *predecessors;       // 0xc: the edges to the instructions that wait for this one
    tagDAGNODE *next;               // 0x10: the ready list
    tagDAGNODE *prev;               // 0x14
    int field_18;
    Tuple *atom;                    // 0x1c
    int field_20;
    unsigned short count_a;         // 0x24: dependences not yet satisfied
    unsigned short field_26;
    unsigned short count_b;         // 0x28: those of them that can be broken
    unsigned short field_2a;
    int heuristic;                  // 0x2c
    unsigned priority;              // 0x30
    unsigned position;              // 0x34: the earliest cycle
    unsigned short field_38;
    unsigned short field_3a;        // 0x3a: place in the source order
    unsigned char field_3c;
    unsigned char field_3d;
    short func_unit;                // 0x3e
    unsigned char field_40;         // 0x40: scheduler flags
};

enum { NODE_SCHEDULED = 0x10 };     // in tagDAGNODE::field_40

struct FuncUnit {
    short field_0;
    short field_2;
    int field_4;
    int avail;                      // 8: cycles until the unit is free
};

// The scheduler's part of the thread's state, seen from offset 8 of the thread's block.
struct SchedTls {
    char field_0[0x11418];
    tagDAGNODE *readyHead;          // 0x11418 (tls_11420)
    tagDAGNODE *readyTail;          // 0x1141c
    int readyCount;                 // 0x11420
    tagDAGNODE *selected[4];        // 0x11424: the instructions issued in this cycle
    tagDAGNODE *first;              // 0x11434
    tagDAGNODE *last;               // 0x11438: the artificial node that ends the graph
    int issued;                     // 0x1143c (tls_11444)
    int field_11440;
    int cycle;                      // 0x11444 (tls_1144c)
    int beforeRegalloc;             // 0x11448
    tagDAGNODE *lastIssued;         // 0x1144c (tls_11454)
    char field_11450[0x11bf8 - 0x11450];
    FuncUnit units[5];              // 0x11bf8 (tls_11c00)
    short issueWidth;               // 0x11c34
    short field_11c36;
    short unitCount;                // 0x11c38
    short field_11c3a;
    short (*getFuncUnit)(tagDAGNODE *node, tagDAGNODE **selected, int count);   // 0x11c3c
    int field_11c40;
    int separateIndex;              // 0x11c44: one more than the place of the last separately issued instruction
    int separateCycle;              // 0x11c48: and its cycle
};

extern __declspec(thread) SchedTls tls_8;
extern __declspec(thread) tagDAGNODE *tls_11454;    // SchedTls::lastIssued
extern __declspec(thread) short tls_11c3c;          // SchedTls::issueWidth

void SchmdComputeDynamicPriority(tagDAGNODE *ready, unsigned cycle);
int SchmdShouldDelayForMacroFusion(tagDAGNODE *node);
int SchmdTupRequiresSeparaterResource(Tuple *atom);
void SchRemoveFromReadyList(tagDAGNODE *node);
void SchAddToReadyList(tagDAGNODE *node);
tagDAGEDGE *SchmdHasFoldableAGI(tagDAGNODE *first, tagDAGNODE *second);
int SchmdBreakDep(tagDAGEDGE *edge);

// The place of `node` on the ready list: before the first instruction of lower priority, or of the same priority and
// later in the source. False when it belongs at the end.
static __forceinline bool FindPlace(tagDAGNODE *node, tagDAGNODE *head, tagDAGNODE *&place)
{
    for (place = head; place; place = place->next) {
        if (node->priority == place->priority) {
            if (node->field_3a < place->field_3a)
                return true;
        } else if (node->priority > place->priority) {
            return true;
        }
    }
    return false;
}

// SchAddToReadyList (readylist.cpp), as the original has it inlined where the list is sorted again.
static __forceinline void InsertReady(SchedTls *state, tagDAGNODE *node)
{
    ++state->readyCount;
    if (!state->readyHead) {
        state->readyTail = node;
        state->readyHead = node;
        node->prev = 0;
        node->next = 0;
        return;
    }
    tagDAGNODE *place;
    if (FindPlace(node, state->readyHead, place)) {
        node->next = place;
        node->prev = place->prev;
        if (place->prev)
            place->prev->next = node;
        else
            state->readyHead = node;
        place->prev = node;
        return;
    }
    state->readyTail->next = node;
    node->prev = state->readyTail;
    state->readyTail = node;
    node->next = 0;
}

// Whether `node` waits, through a dependence that could be broken, for an instruction that can itself be issued by
// the next cycle.
static __forceinline bool WaitsForReadyProducer(tagDAGNODE *node, unsigned cycle)
{
    for (tagDAGEDGE *edge = node->successors; edge; edge = edge->next) {
        if (edge->kind >= 0x10) {
            tagDAGNODE *producer = edge->node;
            if (!(producer->field_40 & NODE_SCHEDULED) && producer->count_a == producer->count_b
                && producer->position <= cycle + 1)
                return true;
        }
    }
    return false;
}

// A read of its own, not through SchSelectInstrs' pointer: the original addresses it from the thread's block at the end
// of the loop and from the pointer before it.
static __forceinline int IssueWidth()
{
    SchedTls *state = &tls_8;
    return state->issueWidth;
}

// @ 0x100e5600 forced 0,19,20,21,22,23,24,25,31,26,30,32,34,35,36,37,62,38,40,46,47,50,51,52,53,54,56,57,59,60,61,33,58,1,2,4,5,6,9,10,11,16,17,18,7,8,12,13,15,3,48,49,27,28,29~,55,14,41,42,43,44,45,39; cse L37#4 off; cse L68#3 off; cse L13#9 off; cse L69#2 off; swap 195
int __fastcall SchSelectInstrs(unsigned cycle)
{
    SchedTls *state = &tls_8;
    SchmdComputeDynamicPriority(state->readyHead, cycle);

    // The priorities have changed: sort the list again.
    tagDAGNODE *node = state->readyHead;
    if (state->readyCount > 1) {
        state->readyTail = 0;
        state->readyHead = 0;
        state->readyCount = 0;
        while (node) {
            tagDAGNODE *next = node->next;
            InsertReady(state, node);
            node = next;
        }
    }

    int count = 0;
    if (count < state->issueWidth) {
        do {
            SchedTls *state = &tls_8;       // again: this keeps the index of `selected` a number, as in the original

            // The first instruction on the list that can be issued now.
            int unit;
            int delay;
            for (node = state->readyHead; node; node = node->next) {
                if (node == state->last)
                    return count;
                unit = state->getFuncUnit(node, state->selected, count);
                if (unit < 0)
                    continue;
                if (SchmdShouldDelayForMacroFusion(node))
                    continue;
                if (WaitsForReadyProducer(node, cycle))
                    continue;
                if (state->units[unit].avail > 0)
                    delay = state->units[unit].avail;
                else
                    delay = 0;
                if (node->position <= cycle + delay)
                    break;
            }
            if (!node)
                return count;

            if (SchmdTupRequiresSeparaterResource(node->atom)) {
                state->separateCycle = state->cycle;
                state->separateIndex = state->issued + 1 + count;
            }
            SchRemoveFromReadyList(node);
            state->selected[count] = node;
            node->field_40 |= NODE_SCHEDULED;
            node->func_unit = unit;

            // It overtakes producers it still waits for: rewrite the instructions so that it no longer depends on them.
            // Otherwise, after an instruction of opcode 0x114, fold that one's effect into its address.
            if (node->count_a > 0) {
                tagDAGEDGE *edge = node->successors;
                while (edge) {
                    tagDAGEDGE *next = edge->next;
                    if (!(edge->node->field_40 & NODE_SCHEDULED)) {
                        SchmdBreakDep(edge);
                        if (node->count_a == 0)
                            break;
                    }
                    edge = next;
                }
            } else if (state->lastIssued && state->lastIssued->atom->opcode == 0x114) {
                tagDAGEDGE *edge = SchmdHasFoldableAGI(state->lastIssued, node);
                if (edge) {
                    ++state->lastIssued->field_26;
                    ++node->count_a;
                    ++node->count_b;
                    SchmdBreakDep(edge);
                }
            }

            for (tagDAGEDGE *edge = node->predecessors; edge; edge = edge->nextDependent) {
                unsigned ready = edge->stallCount + delay + cycle;
                if (ready > edge->field_c->position)
                    edge->field_c->position = ready;
                tagDAGNODE *dependent = edge->field_c;
                int wasReady = dependent->count_a == dependent->count_b;
                if (edge->kind)
                    --dependent->count_b;
                --dependent->count_a;
                if (!wasReady && dependent->count_a == dependent->count_b)
                    SchAddToReadyList(dependent);
            }
            tls_11454 = node;
        } while (++count < IssueWidth());
    }
    return count;
}
