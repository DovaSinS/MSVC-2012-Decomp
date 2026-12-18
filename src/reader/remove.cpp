// Removing the base component from a tuple.
#include "fleet/reader_s073.h"

// @ 0x101e2300 open other: the disassembly's masked-kind loop and constant-building sequence do not follow from a straightforward source yet
void RdrRemoveBaseComp(Tuple *t)
{
    Tuple *s = t->src;
    Tuple *p = s->next;
    if (!((1 << p->kind) & 6) || !p->field_24->prev)
        return;
    for (Tuple *n = p; n; n = n->next) {
        if (n->kind != 6)
            continue;
        Tuple *a = n->src;
        if (!a || !((1 << a->kind) & 6) || !a->field_24->prev)
            continue;
        Tuple *b = n->dst;
        if (!b || !((1 << b->kind) & 6) || !b->field_24->prev)
            continue;
        SduRemoveNoEffectDef(a);
    }
    int val = s->next->type.bits & 0xfff;
    Tuple *c = MakeIntConst(val);
    ReplaceSrc(t, c);
}
