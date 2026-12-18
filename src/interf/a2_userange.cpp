// interf.obj: interference tests between tuples.
#include "internal.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x10160b40 forced 0,11,12,1,2,5,3,4,6,9,10,14,15,7,8,13
Tuple *__fastcall ItfUseOrDefInRange(Tuple *first, Tuple *end, Tuple *probe)
{
    Tuple *stop = end->next;
    for (Tuple *t = first; t != stop; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *s = t->src; s; s = s->next) {
            if (ItfPartialInterf(s, probe))
                return t;
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            if (ItfPartialInterf(d, probe))
                return t;
        }
    }
    return 0;
}
