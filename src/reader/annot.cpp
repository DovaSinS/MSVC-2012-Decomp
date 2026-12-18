// build: ltcg
// Unlinking the arguments of an IV_ANNOTATION tuple.
#include "fleet/reader_s073.h"

// The real Remove never reads its second argument; keep that fact local so the
// whole-program build may leave the register alone across the call.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::FreeList(t);
}

// @ 0x101e25d0 open schedule: the original rotates the loop test to the bottom; this build keeps a test at the top
void RdrUnlinkAndFreeArgsOf_IV_ANNOTATION(Tuple *t)
{
    for (Tuple *a = t->src; a; a = a->next) {
        if (a->kind == KIND_PAS)
            continue;
        Tuple *prev = a->field_24->prev;
        int x = (int)prev->src;
        if (!((1 << ((Tuple *)x)->kind) & 6))
            continue;
        Tuple *y = ((Tuple *)x)->field_24->prev;
        if (!y)
            continue;
        Tuple::Remove(y, x);
        Tuple::Remove(prev, x);
    }
}
