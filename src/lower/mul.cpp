// Lowering: choosing the multiply opcode for a tuple.
#include "tuple.h"

extern unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x1019b270 open regalloc: the original keeps the type bits in eax and the shifted mask in edx and emits `sete; add` for both opcodes; this build keeps them in the opposite registers and uses sbb/neg arithmetic
Tuple *__fastcall LoMul(Tuple *t)
{
    unsigned bits = t->type.bits;
    unsigned base = (bits >> 12) & 0x1f;
    unsigned op;
    if (((1u << base) & 0x1e) != 0) {
        if ((unsigned short)(bits & 0xfff) <= 1)
            op = 0xf4;
        else
            op = 0xf5;
    } else {
        op = 0x166 + ((bits & 0xfff) == 4);
    }
    t->opcode = MapOpcode(op);
    return t;
}
