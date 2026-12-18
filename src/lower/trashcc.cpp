// Lowering: whether a tuple can trash the condition codes.
#include "fleet/lower_main.h"

// @ 0x100b24c0 forced 0,1,3,5,8,6,7,9,12,13,15,10,11,14,2,4
int __fastcall LoTupMayTrashCC(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 14 || (kind > 24 && kind <= 26))
        return 1;
    if (!(t->flags & 1))
        return LoIsAlignedLoadCandidate(t);
    for (Tuple *p = t->src; p; p = p->next)
        if (LoIsAlignedLoadCandidate(p))
            return 1;
    for (Tuple *p = t->dst; p; p = p->next)
        if (LoIsAlignedLoadCandidate(p))
            return 1;
    return 0;
}
