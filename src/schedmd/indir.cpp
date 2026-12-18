// Find the indirect-register definition that feeds one of an instruction's operands.
#include "tuple.h"

// @ 0x100e7160 open schedule: the original keeps both chain walks in unrotated loops that jump back to their top test and duplicates the two candidate checks; this compiler rotates the walks and shares the checks, one byte shorter.
Tuple *__fastcall SchmdFindIndir(Tuple *instr, tagSYM *sym)
{
    Tuple *t = instr->src;
    while (t && t->kind != 6)
        t = t->next;
    if (!t) {
        t = instr->dst;
        while (t && t->kind != 6)
            t = t->next;
        if (!t)
            return 0;
    }
    Tuple *candidate = t->dst;
    if (candidate) {
        if (candidate->kind == KIND_REG && candidate->reg == sym)
            return t;
        return 0;
    }
    candidate = t->src;
    if (candidate && candidate->kind == KIND_REG && candidate->reg == sym)
        return t;
    return 0;
}
