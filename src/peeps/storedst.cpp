// Store destination compared with the second source, SSA peepholes.
#include "tuple.h"

extern int __fastcall MscIsTupCopy(Tuple *t, int n);

// @ 0x101998f0 open regalloc: the original leaves edx untouched at both MscIsTupCopy calls and shares one epilogue across the return paths (111 bytes); the build zeroes edx for the second argument and inlines each return (115 bytes)
int __fastcall PpIsStoreDstSameAsSrc2(Tuple *t)
{
    int one = 1;
    Tuple *p = t->src->next;
    if (p->kind != one)
        return 0;
    int sym = p->field_24;
    Tuple *s = t->next;
    if (!s)
        return 0;
    if (!(s->flags & one))
        return 0;
    if (!MscIsTupCopy(s, 0))
        return 0;
    if (s->dst->kind != one)
        return 0;
    if (s->dst->field_24 == sym)
        return 1;
    s = s->next;
    if (!s)
        return 0;
    if (!(s->flags & one))
        return 0;
    if (!MscIsTupCopy(s, 0))
        return 0;
    if (s->dst->kind != one)
        return 0;
    return s->dst->field_24 == sym;
}
