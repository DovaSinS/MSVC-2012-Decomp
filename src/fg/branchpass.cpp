// Recording the estimated pass count on the tuples of a branch.
#include "tuple.h"

// @ 0x10178bb0 open layout: 60 bytes of the original are in a cold piece, and the branch-opcode tests are rearranged there
void __fastcall FgSetBranchPassCount(Tuple *t, Tuple *target, unsigned long count)
{
    Tuple *a = t->src;
    if (!a || a == target)
        return;
    Tuple *c = (Tuple *)a->type.bits;
    if (c->kind != 0x11 || c->field_3c != 0)
        return;
    unsigned op = c->opcode;
    if (op == 0x54d || op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f
        && op != 0x6ae && op != 0x6af)
        return;
    a->prev = (Tuple *)count;
    for (Tuple *p = a->next; p; p = p->next)
        p->prev = (Tuple *)-1;
}
