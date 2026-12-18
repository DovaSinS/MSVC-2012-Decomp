// The symbol-set operand of a tuple list.
#include "tuple.h"

// @ 0x101b0c80 forced 0,3,1,4,2
Tuple *LoptFindSymSet(Tuple *t)
{
    while (t && t->kind != KIND_PAS)
        t = t->next;
    return t;
}
