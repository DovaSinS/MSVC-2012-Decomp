#include "tuple.h"

// @ 0x1008a6c0 exact
Tuple *__fastcall LurCorrespondingInstructionInBaseline(Tuple *a, Tuple *b)
{
    if (!(a->flags & TUPLE_IS_INSTR))
        return 0;
    int id = a->field_2c;
    if (!id)
        return 0;
    for (; b; b = b->next) {
        if ((b->flags & TUPLE_IS_INSTR) && b->field_2c == id)
            return b;
    }
    return 0;
}
