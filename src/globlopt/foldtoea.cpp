// Folding a tuple into an effective-address operand.
#include "tuple.h"

// @ 0x100e8380 open layout: the original has a profile-split switch on the tuple kind and a 64-bit bounds check in the kind-7 case; the build's block placement and registers differ.
Tuple *__fastcall LoptFoldToEa(Tuple *t, Tuple *a)
{
    unsigned long opcode = 0x4fe;
    Tuple *d = a;
    long offset = 0;
    if (t->kind == 0)
        return 0;
    if (t->kind <= 2) {
        opcode = 0x4ff;
        d = t;
    } else if (t->kind == 3) {
        offset = (long)t->sym;
        d = t;
    } else if (t->kind == 7) {
        long lo = t->field_2c;
        long hi = (long)t->reg;
        if (hi > 0 || lo < 0 || (unsigned long)hi > 0x7fffffffu ||
            (hi == -1 && (unsigned long)lo >= 0x80000000u))
            return 0;
        offset = lo;
        d = t;
    } else {
        return 0;
    }
    return Tuple::MakeEa(opcode, t->type, (tagSYM *)t, offset, d, a);
}
