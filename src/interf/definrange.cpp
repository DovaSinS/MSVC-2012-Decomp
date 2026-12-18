// Interference of a range of instructions with a tuple.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// The first instruction from `first` up to `last` whose results interfere with `other`.
// @ 0x1016c3c0 forced 0,7,8,1,2,3,4,5,6,10,11,9
Tuple *__fastcall ItfDefInRange(Tuple *first, Tuple *last, Tuple *other)
{
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *d = t->dst; d; d = d->next)
                if (ItfPartialInterf(d, other))
                    return t;
        }
    }
    return 0;
}
