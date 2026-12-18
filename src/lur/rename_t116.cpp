// LurRenameReductionInstrs: give a reduction's leaves a fresh promoted temp variable.

#include "lur.h"
#include "sym.h"

Tuple *__fastcall MakeTmpVar(tagSYM *sym, int size);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int flag);
int __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);
void __fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
void __fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);

// frame: the body and calls are complete, but the build allocates a different frame (it pushes ecx where the original reserves stack with `sub esp,0xc`) and keeps the two leaf walks in shared blocks instead of the original's two copies.
// @ 0x101ac190 open frame: the build pushes ecx instead of reserving 0xc and shares the two leaf walks
Tuple *__fastcall LurRenameReductionInstrs(Tuple *a, Tuple *b)
{
    Tuple *dst = b->dst;
    tagSYM *sym = dst->sym;
    Tuple *tmp = MakeTmpVar(sym, dst->field_14);
    SymPromoteTmpvar(tmp->sym, 1);
    for (Tuple *t = a; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->kind == 2 && LurSymsEqual(s->sym, sym))
                ReplaceSrc(t, s, Tuple::Copy(tmp, 0));
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind == 2 && LurSymsEqual(d->sym, sym))
                ReplaceDst(t, d, Tuple::Copy(tmp, 0));
        }
    }
    return tmp;
}
