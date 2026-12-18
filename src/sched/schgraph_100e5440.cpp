// The core list scheduler: fill the graph, then repeatedly select a group of
// independent instructions, link them into the output list and age the units.
struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
    int field_10;
    unsigned short field_14;
};

struct Tuple {
    void *vtable;
    Tuple *next;
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;        // d
    unsigned char field_e;
    unsigned char condition;
    int type;                   // 10
    int field_14;
    Tuple *prev;                // 18
};

struct tagDAGNODE {
    int field_0;
    tagDAGNODE *field_4;        // 4, links the nodes of the graph
    tagDAGEDGE *successors;     // 8
    tagDAGEDGE *predecessors;   // c
    tagDAGNODE *field_10;       // 10
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;                // 1c
    int field_20;
    unsigned short count_a;     // 24, unsatisfied dependences
    unsigned short field_26;
    unsigned short count_b;     // 28
    unsigned short field_2a;
    int heuristic;              // 2c
    int priority;               // 30
    unsigned position;          // 34
    int field_38;
    unsigned char field_3c;     // 3c, time charged to the unit
    unsigned char field_3d;
    unsigned short func_unit;   // 3e
    unsigned char field_40;     // 40, scheduler flags
};

struct tagDAGGRAPH {
    tagDAGNODE *first;
    tagDAGNODE *last;
};

struct FuncUnit {
    int avail;
    char rest[8];               // 0xc bytes per functional unit
};

struct PairingHeuristics {
    short field_0[4];
    short field_8;
};

extern __declspec(thread) int tls_11444;
extern __declspec(thread) int tls_11448;
extern __declspec(thread) tagDAGNODE *tls_1143c;
extern __declspec(thread) tagDAGNODE *tls_11440;
extern __declspec(thread) int tls_11454;
extern __declspec(thread) int tls_11424;
extern __declspec(thread) int tls_11428;
extern __declspec(thread) tagDAGNODE *tls_11424_nodes[];
extern __declspec(thread) tagDAGNODE *tls_11420;
extern __declspec(thread) int tls_1144c;
extern __declspec(thread) short tls_11c40;
extern __declspec(thread) FuncUnit tls_11c08[];
extern __declspec(thread) char *tls_850;
extern __declspec(thread) Tuple *tls_1141c;
extern __declspec(thread) PairingHeuristics *tls_1140c;
extern __declspec(thread) int tls_11450;

void __fastcall SchmdResetFuncUnit();
void __fastcall SchAddToReadyList(tagDAGNODE *node);
int __fastcall SchSelectInstrs(unsigned);
int __fastcall SchmdDagThroughput(tagDAGNODE *node);

// @ 0x100e5440 open layout: the original has 35 bytes in a cold area and its loop, the n>1 flag-clearing path and the two issue paths are placed by the profile; plain source puts them in one block and sizes differently (445 against 401 bytes)
void __fastcall SchSchedGraph(tagDAGGRAPH *g)
{
    tls_11444 = 0;
    tls_11448 = 0;
    tls_1143c = g->first;
    tls_11440 = g->last;
    tls_11454 = 0;
    SchmdResetFuncUnit();
    tls_11424 = 0;
    tls_11420 = 0;
    tls_11428 = 0;
    tls_1143c->field_40 |= 0x10;

    // Nodes that only depend on the graph's artificial start node are ready.
    tagDAGEDGE *e = tls_1143c->predecessors;
    while (e) {
        tagDAGNODE *node = e->field_c;
        if (--node->count_a == node->count_b)
            SchAddToReadyList(node);
        e = e->field_0;
    }

    tls_1144c = 0;
    while (tls_11420 && tls_11420 != tls_11440) {
        int n = SchSelectInstrs(tls_1144c);
        if (n <= 0) {
            // No instruction could issue in this cycle: age every unit.
            ++tls_1144c;
            for (int u = 0; u < tls_11c40; ++u)
                --tls_11c08[u].avail;
            continue;
        }

        if (n > 1) {
            // The selected group has already been issued by SchSelectInstrs;
            // drop the bit that marks each node as a candidate.
            for (int i = 2; n > 0; ++i, --n) {
                Tuple *atom = tls_11424_nodes[i]->atom;
                atom->flags &= ~4;
            }
            continue;
        }

        // Fast path for a single selected node: append it and charge its unit.
        tagDAGNODE *node = tls_11424_nodes[2];
        Tuple *atom = node->atom;
        tls_1141c->next = atom;
        atom->prev = tls_1141c;
        tls_1141c = atom;
        ++tls_11444;

        if ((unsigned)atom->opcode > 0 && (unsigned)atom->opcode < 0x4f5) {
            int unit = node->func_unit;
            if (tls_850[0x398] & 0x40) {
                int tp = SchmdDagThroughput(node);
                if (tp > tls_11c08[unit].avail)
                    tls_11c08[unit].avail = tp;
            } else {
                if (tls_11c08[unit].avail < 0)
                    tls_11c08[unit].avail = 0;
                tls_11c08[unit].avail += node->field_3c;
            }
        } else {
            tls_11c08[0].avail = 0;
        }
    }
}
