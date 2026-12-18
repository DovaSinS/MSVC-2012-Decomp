// Recognising and matching destructor calls.
#include "fgopt_internal.h"

// @ 0x10167260 open other: the original shares bases in callee-saved registers and has no null checks at these points; source structure differs
bool __fastcall CompareDestructors(Tuple *a, Tuple *b)
{
    tagSYMBOL *sa = Tuple::GetCallFeSym(a);
    tagSYMBOL *sb = Tuple::GetCallFeSym(b);
    if (sa != sb)
        return false;
    Tuple *x = a->src;
    Tuple *y = b->src;
    void *xb = ((Tuple **)x->next->field_24)[0x18 / 4];
    void *yb = ((Tuple **)y->next->field_24)[0x18 / 4];
    Tuple *xs = ((Tuple **)xb)[0x30 / 4];
    Tuple *ys = ((Tuple **)yb)[0x30 / 4];
    if (((int *)xs)[0x24 / 4] != ((int *)ys)[0x24 / 4])
        return false;
    Tuple *xn = (Tuple *)x->next;
    Tuple *yn = (Tuple *)y->next;
    if (xn->next == 0)
        return yn->next == 0;
    if (yn->next == 0)
        return false;
    void *xc = ((Tuple **)xn->next->field_24)[0x18 / 4];
    void *yc = ((Tuple **)yn->next->field_24)[0x18 / 4];
    int *xp = (int *)((Tuple **)xc)[0x30 / 4];
    int *yp = (int *)((Tuple **)yc)[0x30 / 4];
    if (xp[0x28 / 4] != yp[0x28 / 4] || xp[0x2c / 4] != yp[0x2c / 4])
        return false;
    xn = (Tuple *)xn->next;
    yn = (Tuple *)yn->next;
    if (!xn || !yn) return false;
    xc = ((Tuple **)xn->next->field_24)[0x18 / 4];
    yc = ((Tuple **)yn->next->field_24)[0x18 / 4];
    xp = (int *)((Tuple **)xc)[0x30 / 4];
    yp = (int *)((Tuple **)yc)[0x30 / 4];
    if (xp[0x28 / 4] != yp[0x28 / 4] || xp[0x2c / 4] != yp[0x2c / 4])
        return false;
    xn = (Tuple *)xn->next;
    yn = (Tuple *)yn->next;
    if (!xn || !yn) return false;
    xc = ((Tuple **)xn->next->field_24)[0x18 / 4];
    yc = ((Tuple **)yn->next->field_24)[0x18 / 4];
    xp = (int *)((Tuple **)xc)[0x30 / 4];
    yp = (int *)((Tuple **)yc)[0x30 / 4];
    return xp[0x24 / 4] == yp[0x24 / 4];
}

// @ 0x10166c10 open other: too many instructions; source structure and register allocation differ
Tuple *__fastcall MatchDestructor(Tuple *t, Tuple *&out)
{
    if (t->opcode != 0x545)
        return 0;
    Tuple *p = t->prev;
    out = p;
    if (p->opcode == 0x50d)
        p = p->prev;
    else if (p->opcode != 0x591 || Tuple::GetCallFeSym(p) == 0)
        return 0;
    Tuple *s = (Tuple *)p->src;
    if (!s || !s->next)
        return 0;
    Tuple *n = s->next;
    if (((1u << n->kind) & 6) == 0 || n->field_24 == 0)
        return 0;
    Tuple *b = (Tuple *)((Tuple **)n->field_24)[0x18 / 4];
    if (!b) return 0;
    Tuple *c = (Tuple *)b->src;
    if (((Tuple *)c)->kind != 3)
        return 0;
    b = (Tuple *)((Tuple **)n->field_24)[0x18 / 4];
    c = (Tuple *)b->src;
    if (c->kind != 7) return 0;
    Tuple *d = n->next;
    if (!d) return 0;
    void *db = ((Tuple **)d->field_24)[0x18 / 4];
    Tuple *dc = (Tuple *)((Tuple **)db)[0x30 / 4];
    if (dc->kind != 7) return 0;
    d = d->next;
    if (!d) return 0;
    db = ((Tuple **)d->field_24)[0x18 / 4];
    dc = (Tuple *)((Tuple **)db)[0x30 / 4];
    return dc->kind == 4 ? t : 0;
}
