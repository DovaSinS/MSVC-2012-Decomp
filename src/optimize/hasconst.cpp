#include "tuple.h"

// The first constant of an operand list, integer (7) or floating (8), or 0.
// @ 0x101a4c00 forced 0,4,5,1,2,3,6,7,8
Tuple *OptHasConst(Tuple *list)
{
    for (; list; list = list->next)
        if (list->kind == 7 || list->kind == 8)
            return list;
    return 0;
}
