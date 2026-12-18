// Adding all control-flow arcs to a flow graph.
#include "flowblocks.h"

extern void *__fastcall getmem(unsigned size, unsigned count);
extern __declspec(thread) unsigned long tls_index;
extern __declspec(thread) int tls_dd28;
extern __declspec(thread) int tls_dc4c;

struct ArcExtra {
    int counts[2];
    int field_18;
    int field_1c;
    unsigned char taken;
};

// @ 0x101099a0 open other: the build merges the arc allocation into one helper and decodes the opcode dispatch with a jump table in a different order; the original keeps [ebp-8]/[ebp-4] state and has two distinct cold FgAddArc allocation paths
void __fastcall FgAddAllArcs(tagFUNC *f)
{
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        Tuple *marker = b->marker;
        Tuple *instr = (Tuple *)*(void **)((char *)marker + 0x1c);
        Tuple *last = instr->next;
        if (last->kind == 0x1a)
            continue;

        bool prevTaken = false;
        for (tagBLOCK *p = f->graph->first; p != b; p = p->next)
            prevTaken = true;

        tagARC *arc = nullptr;
        if (prevTaken) {
            void *pool = *(void **)((char *)f->graph + 0x20);
            if (pool) {
                arc = (tagARC *)getmem(*(unsigned *)((char *)f->graph + 0x18),
                                       *(unsigned *)((char *)f->graph + 0x10));
            } else {
                arc = (tagARC *)getmem(*(unsigned *)((char *)f->graph + 0x18),
                                       *(unsigned *)((char *)f->graph + 0x10));
            }
            arc->source = b;
            arc->destination = b->next;
            arc->nextOut = b->outgoing;
            arc->nextIn = b->next->incoming;
            b->outgoing = arc;
            b->next->incoming = arc;
            ArcExtra *x = (ArcExtra *)arc;
            x->counts[0] = 0;
            x->counts[1] = 0;
            x->field_18 = 0;
            x->field_1c = 0;
            x->taken = 0;
            x->counts[1] = -1;
        }

        tagBLOCK *succ = b->next;
        for (tagARC *a = succ->outgoing; a; a = a->nextOut)
            succ = a->destination;

        Tuple *term = (Tuple *)*(void **)((char *)b->marker + 0x20);
        Tuple *ti = (Tuple *)*(void **)((char *)term + 0x18);
        unsigned char k = ti->kind;
        unsigned op = ti->opcode;
        int dest = 0;
        if (k == 0x16 || op == 0x16a) {
            dest = 1;
        } else if (k >= 0xf && k <= 0x17) {
            if (op == 0x59f)
                dest = 2;
            else if (ti->field_3c || op == 0x54d || op > 0x5bb &&
                     op != 0x71d && op != 0x627 && op != 0x63f &&
                     op != 0x6ae && op != 0x6af)
                dest = 0;
            else
                dest = 3;
        } else {
            dest = tls_dd28;
        }

        if (dest == 1 || dest == 3) {
            tagBLOCK *target = (tagBLOCK *)*(void **)((char *)ti + 0x30);
            if (target) {
                Tuple *s = target->marker;
                if (s->kind == 0x1d || (s->flags & 2)) {
                    if (!tls_dc4c) {
                        tagARC *a = (tagARC *)getmem(*(unsigned *)((char *)f->graph + 0x18),
                                                     *(unsigned *)((char *)f->graph + 0x10));
                        a->source = b;
                        a->destination = target;
                        a->nextOut = b->outgoing;
                        a->nextIn = target->incoming;
                        b->outgoing = a;
                        target->incoming = a;
                        ArcExtra *x = (ArcExtra *)a;
                        x->counts[0] = 0;
                        x->counts[1] = -1;
                    }
                }
            }
        }
    }
}
