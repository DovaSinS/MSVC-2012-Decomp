// Decide whether a tuple is an opcode that produces a linear address.
#include "tuple.h"

// @ 0x10089730 open regalloc: the build swaps the 0xfff mask and the constant 8 between esi and edx, emits a branchless sbb/neg for the final comparison, and returns the first three opcodes through a rotated test
int __fastcall LurOpcodeForLinearAddress(Tuple *t)
{
    unsigned op = (unsigned)t->opcode;
    if (op == 0x52c)
        return 1;
    if (op == 0x52e || op == 0x530)
        return 1;
    if (op != 0x514)
        return 0;
    if ((unsigned short)(t->dst->type.bits & 0xfff) != 8)
        return 0;
    if ((unsigned short)(t->src->type.bits & 0xfff) < 8)
        return 1;
    return 0;
}
