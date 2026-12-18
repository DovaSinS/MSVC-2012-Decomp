// Expanding an address move into an explicit memory reference.
#include "peeps.h"

// @ 0x10080a40 open layout: the original shares several early-exit blocks under the profile's block placement;
// the plain build keeps them apart and uses a different register for the instruction pointer.
int __fastcall PpExpandAddrMov(Tuple *t)
{
    if (t->opcode != 0x13b)
        return 0;
    Tuple *s = (Tuple *)t->src;
    if (s->kind != 3)
        return 0;
    tagSYM *sym = (tagSYM *)s->sym;
    tagSYM *ref = sym->field_c;
    if (!sym->field_28) {
        s->sym = ref;
        return 0;
    }
    if (!ref || ref->field_44 < 2)
        return 0;
    Tuple *d = (Tuple *)t->dst;
    if (d->kind != 1)
        return 0;
    Tuple *u = s->next;
    if (!(u->flags & 1))
        return 0;
    Tuple *found = (Tuple *)FindSrcSym(u, 0);
    if (!found || !(found->flags & 0x80))
        return 0;

    TupleType vt = s->type;
    Tuple *reg = (Tuple *)LoMakeTmpVarReg(vt);
    ((tagSYM *)reg->sym)->field_44 = 1;
    ((tagSYM *)reg->sym)->field_40 = 1;
    Tuple *ea = (Tuple *)MakeEa(0x4fe, vt, 0, sym->field_28, 0, 0);
    Tuple *un = (Tuple *)MakeUnary(0x114, vt, ea, reg, Tuple::InsertAfter, t);
    ((tagSYM *)d->sym)->field_3c = (tagSYM *)un;
    ((tagSYM *)d->sym)->field_38 = t;
    ((tagSYM *)d->sym)->field_c->field_38 = un;
    ReplaceDst(t, t->dst, un, 0);
    s->sym = ref;
    return 1;
}
