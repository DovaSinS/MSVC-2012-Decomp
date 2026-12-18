// Whether a definition move can be deleted, SSA peepholes.
#include "tuple.h"

extern int __fastcall ItfPartialInterf(Tuple *dst, Tuple *src);

// @ 0x10080f40 open regalloc: the original spills t, b and the src head into three stack slots (sub esp,0xc) and loops from the flags test with t in eax/es; the build keeps t in esi and b in eax, reserves only two slots with push ecx/push ecx, and peels the first equality check into the prologue (88 bytes differ)
int __fastcall PpCanDeleteDefMov(Tuple *t, Tuple *b)
{
    if (t == b)
        return 1;
    Tuple *a = t;
    for (;;) {
        if (!(a->flags & TUPLE_IS_INSTR))
            return 0;
        Tuple *dst = a->dst;
        if (dst) {
            Tuple *src = a->src;
            for (Tuple *d = dst; d; d = d->next) {
                for (Tuple *s = src; s; s = s->next) {
                    if (ItfPartialInterf(d, s))
                        return 0;
                }
            }
        }
        a = a->next;
        if (a == b)
            return 1;
    }
}
