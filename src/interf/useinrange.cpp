// Finding the first tuple of a range with an operand that interferes with a tuple.
#include "internal.h"

int ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x1016da30 layout
Tuple *ItfUseInRange(Tuple *first, Tuple *last, Tuple *with)
{
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *d = t->src; d; d = d->next) {
                if (ItfPartialInterf(d, with))
                    return t;
            }
        }
    }
    return 0;
}
