// Look for an "and" of two operands that is equivalent to a given leaf.
#include "tuple.h"

// @ 0x101a4720 open regalloc: the original keeps a stack frame for stack alignment and tests the list at the top; this build shrink-wraps the frame and tests at the bottom.
Tuple *__fastcall OpeqSearchForAndOfOpr(Tuple *t, Tuple *b)
{
    if (t->opcode == 0x531) {
        if (Tuple::CmpLeafs(t->src, b) == 0 && t->src->next->kind == 7)
            return t;
        return 0;
    }
    Tuple *p = t->src;
    while (p) {
        if (((1u << p->kind) & 6) != 0) {
            Tuple *x = (Tuple *)p->sym;
            if (x->prev) {
                Tuple *r = OpeqSearchForAndOfOpr((Tuple *)x->prev, b);
                if (r) return r;
            }
            p = p->next;
        } else {
            if (Tuple::CmpLeafs(p->src, b) == 0 && p->src->next->kind == 7)
                return p;
            return 0;
        }
    }
    return 0;
}
