// interf.obj: report which operands of a range of tuples partially interfere.
#include "internal.h"

int ItfPartialInterf(Tuple *t, Tuple *other);

// @ 0x101595f0 open other: needs the compiler's register choices around the two operand walks
void __fastcall ItfWithOperandInRange(Tuple *first, Tuple *last, Tuple *other,
                                      unsigned char *foundSrc, unsigned char *foundDst)
{
    Tuple *stop = last->next;
    unsigned char src = 0, dst = 0;
    Tuple *t = first;
    while (t != stop) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (!src) {
                for (Tuple *s = t->src; s; s = s->next) {
                    if (ItfPartialInterf(s, other)) {
                        src = 1;
                        break;
                    }
                }
            }
            if (!dst) {
                for (Tuple *d = t->dst; d; d = d->next) {
                    if (ItfPartialInterf(d, other)) {
                        dst = 1;
                        break;
                    }
                }
            }
        }
        t = t->next;
    }
    *foundSrc = src;
    *foundDst = dst;
}
