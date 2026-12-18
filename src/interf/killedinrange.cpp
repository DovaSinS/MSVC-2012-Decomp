// Whether a range of instructions kills a value: walk the destination sets.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x100dcfd0 open layout: the original splits the tuple loop on the `(1u << other->kind) & 0xffe` test into two copies, and has a cold path for non-instruction tuples that restarts the walk with `other` set to the current tuple; here it is one flat loop over t->dst against other->src. The returned-1 epilogue is also reached by more branches there than here.
int __fastcall ItfKilledInRange(Tuple *first, Tuple *last, Tuple *other)
{
    if (!other)
        return 0;
    if (!((1u << other->kind) & 0xffe))
        return 0;
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *d = t->dst; d; d = d->next) {
                for (Tuple *s = other->src; s; s = s->next) {
                    if (ItfPartialInterf(d, s))
                        return 0;
                }
            }
        }
    }
    return 1;
}
