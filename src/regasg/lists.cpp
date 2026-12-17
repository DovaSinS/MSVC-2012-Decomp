// The old register allocator's searches of a tuple's operand lists.
#include "tuple.h"

// Find the register operand with symbol `sym` in the destination list of `t`.
// @ 0x101e3a30 exact
Tuple *__fastcall RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (u->kind == KIND_REG && u->field_28 == (int)sym)
            return u;
    }
    return 0;
}

// Find the register operand with symbol `sym` in the source list of `t`.
// @ 0x101e3a50 exact
Tuple *__fastcall RegFindInSrcList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->src; u; u = u->next) {
        if (u->kind == KIND_REG && u->field_28 == (int)sym)
            return u;
    }
    return 0;
}
