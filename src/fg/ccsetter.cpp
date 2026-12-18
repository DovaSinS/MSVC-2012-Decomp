// Whether a tuple interferes with the setter of a condition code.
#include "tuple.h"

struct tagDAGNODE;
extern unsigned char __fastcall ItfDefInRange(Tuple *a, Tuple *b, Tuple *leaf);
extern unsigned char __fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *leaf);
extern unsigned char __fastcall FindSrcRegInterf(Tuple *t, void *reg);
extern unsigned char __fastcall FindDstRegInterf(Tuple *t, void *reg);
extern void __fastcall assert(const char *msg, int line);
extern const char g_10027b48[];

// @ 0x1016c070 open other: the build keeps the two interference lists in registers and merges the two DAG-node passes; the original uses [ebp-0x14]/[ebp-0x10] and separate loops
unsigned char __fastcall FgTupInterferesWithCCSetter(tagDAGNODE *a, tagDAGNODE *b, Tuple *t)
{
    if (!a || !b) {
        assert(g_10027b48, a ? 0xd34 : 0xd33);
        return 0;
    }
    Tuple *ta = *(Tuple **)((char *)a + 0x1c);
    Tuple *tb = *(Tuple **)((char *)b + 0x1c);

    for (Tuple *p = ta->dst; p; p = p->next)
        if (ItfDefInRange(p, t, p))
            return true;

    for (Tuple *p = t->dst; p; p = p->next)
        if (ItfDefInRange(p, ta, p))
            return true;

    bool found = false;
    tagDAGNODE *nodes[2] = { a, b };
    void *reg = *(void **)((char *)t->src + 0x28);
    for (int i = 0; i < 2 && !found; ++i) {
        Tuple *nodeInstr = *(Tuple **)((char *)nodes[i] + 0x1c);
        for (Tuple *p = nodeInstr->src; p; p = p->next) {
            if (ItfUseOrDefInRange(p, t, p)) {
                found = true;
                break;
            }
            Tuple *x = (Tuple *)p->field_24;
            if (x && *(int *)((char *)x + 0x18)) {
                found = true;
                break;
            }
        }
        if (!found) {
            for (Tuple *q = nodeInstr; q; q = q->next) {
                if (q->kind == 0x1a || !(q->flags & 1))
                    continue;
                if (FindSrcRegInterf(q, reg)) {
                    found = true;
                    break;
                }
                if (FindDstRegInterf(q, reg))
                    found = true;
            }
        }
    }
    return found;
}
