#include "tuple.h"

// 1 when `def` is one of the tuples from `first` up to, not including, `end`.
// @ 0x101b0b80 exact
int DefBetween(Tuple *def, Tuple *first, Tuple *end)
{
    for (; first != end; first = first->next)
        if (first == def)
            return 1;
    return 0;
}
