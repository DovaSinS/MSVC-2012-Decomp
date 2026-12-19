#include "tuple.h"

// @ 0x10173130 forced 0,2,1,3
Tuple *LurDeriveBottomOfCopy(Tuple *copy)
{
    while (copy->next)
        copy = copy->next;
    return copy;
}
