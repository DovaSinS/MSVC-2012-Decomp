#include "tuple.h"

// qsort order: larger hash values first.
// @ 0x100aabb0 forced 0,2,3,1
int OptCmpHashVal(Tuple *a, Tuple *b)
{
    unsigned x = (unsigned)a->prev, y = (unsigned)b->prev;
    if (x < y)
        return 1;
    return x == y ? 0 : -1;
}
