// Rewrites a commutative pair of instructions when one side is a copy of a store.
#include "peeps.h"

// @ 0x10199810 open regalloc: the original keeps t in esi and the second source in ebx; this build assigns those two
// values to other registers and folds the shared exit differently, so the instruction order and prologue differ.
void __fastcall PpCommutativePeep(Tuple *t)
{
    Tuple *src = (Tuple *)t->src;
    if (src->kind != 1)
        return;
    Tuple *srcnext = src->next;
    if (srcnext->kind != 1)
        return;
    tagSYM *v = (tagSYM *)src->sym;
    if (srcnext->sym == v)
        return;

    Tuple *u = t->prev;
    if (MscIsTupCopy(u, src)) {
        Tuple *udst = (Tuple *)u->dst;
        Tuple *usr = (Tuple *)u->src;
        if (udst->kind == 1 && udst->sym == v && usr->kind == 1 &&
            PpIsStoreDstSameAsSrc2(t)) {
            Tuple *a = (Tuple *)Copy(usr, 0);
            if (usr->sym != v) {
                ReplaceSrcMemOpt(usr, usr->src, a, 0);
                ReplaceSrcMemOpt(u, u->src, a, 0);
            } else {
                ReplaceSrc(usr, usr->src, a, 0);
                ReplaceSrc(u, u->src, a, 0);
            }
            return;
        }
    }

    Tuple *dst = (Tuple *)t->dst;
    if (dst->kind != 1 || dst->sym != v)
        return;
    tagSYM *s2 = (tagSYM *)((Tuple *)u->dst)->sym;
    if (s2->field_44 <= 1) {
        Tuple *a = (Tuple *)Copy(u, 0);
        ReplaceSrcMemOpt(u, u->src, a, 0);
        ReplaceSrcMemOpt(t, t->src, a, 0);
    }
}
