// Lowering: whether an instruction's destination has to be a register.
#include "fleet/lower_main.h"

// @ 0x101aab60 open schedule: the original's switch on the opcode class uses a sub-eax chain (sub 0 / sub 3) and keeps the rare opcode comparisons in a cold block; every source form here compiles to test/cmp and one decision tree
unsigned char __fastcall LoMdDstMustBeReg(Tuple *t, Tuple *other, int arg)
{
    unsigned op = t->opcode;
    int cls = g_10006909[op * 11];
    switch (cls) {
    case 0:
        return 1;
    case 3:
        return 0;
    default:
        if (op == 0x126 || op == 0x2b2 || op <= 0x122 || op == 0x54 || op == 0x56 ||
            (op > 0x2b2 && op != 0x32d && op != 0x32f))
            return arg != 0;
        return t->src->kind == 1;
    }
}
