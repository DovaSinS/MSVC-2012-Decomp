// Inverting a branch.
#include "fleet/tuple_s012.h"

extern const unsigned char TupCCInverse[32];

// @ 0x101c1f80 open other: the build rotates the label-skipping loop to a bottom test; the original has a top test
Tuple *__fastcall FgIsInvBranch(Tuple *a, Tuple *b)
{
    Tuple *s = a->prev;
    unsigned char k = s->kind;
    while (k == KIND_LABEL) {
        s = s->prev;
        k = s->kind;
    }
    if (k != 0x11 || !s->field_3c)
        return nullptr;
    if ((s->condition & 0x1f) != TupCCInverse[b->condition & 0x1f])
        return nullptr;
    if (!Tuple::HasBranchLabel(s))
        return nullptr;
    Tuple *x = s->src;
    x = *(Tuple **)((char *)x + 0x24);
    x = *(Tuple **)((char *)x + 0x37);
    x = *(Tuple **)((char *)x + 0x18);
    if (x->kind == KIND_LABEL)
        return nullptr;
    return (x == b) ? s : nullptr;
}
