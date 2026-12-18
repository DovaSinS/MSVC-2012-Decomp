// Whether a value can move across a range of instructions.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x100dd090 open layout: the original rotates the outer loop so the `first == last->next` test sits at the bottom, and gives non-instruction tuples a separate path that walks t->src against other->dst; here the two inner loops (over other->src and other->dst) are fused inside the instruction branch. The profile also moves the return-1 epilogue to a shared tail.
int __fastcall ItfMovableInRange(Tuple *first, Tuple *last, Tuple *other)
{
    Tuple *end = last->next;
    if (first == end)
        return 1;
    for (Tuple *t = first; t != end; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *d = t->dst; d; d = d->next) {
                for (Tuple *s = other->src; s; s = s->next)
                    if (ItfPartialInterf(d, s))
                        return 0;
                for (Tuple *s = other->dst; s; s = s->next)
                    if (ItfPartialInterf(d, s))
                        return 0;
            }
        } else {
            for (Tuple *s = t->src; s; s = s->next)
                for (Tuple *d = other->dst; d; d = d->next)
                    if (ItfPartialInterf(s, d))
                        return 0;
        }
    }
    return 1;
}
