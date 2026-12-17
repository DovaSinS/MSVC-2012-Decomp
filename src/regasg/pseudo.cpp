// Find the pseudo-use of a symbol on an instruction; report the use through `out`.
#include "regasg.h"

// @ 0x101e3b10 exact
Tuple *__fastcall RegFindPseudoUse(tagSYM *sym, Tuple *t, Tuple **out)
{
    if (t->flags & TUPLE_IS_INSTR) {
        for (Tuple *u = t->src; u; u = u->next) {
            if (u->kind == KIND_REG && u->field_28 == (int)sym) {
                *out = u;
                return t;
            }
        }
    }
    return RegFindPseudoUse(sym, t->next, out);
}
