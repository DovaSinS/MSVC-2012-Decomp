#include "tuple.h"

// @ 0x10173130 layout
Tuple *LurDeriveBottomOfCopy(Tuple *copy)
{
    while (copy->next)
        copy = copy->next;
    return copy;
}
