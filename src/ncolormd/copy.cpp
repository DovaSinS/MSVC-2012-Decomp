// Whether an instruction tuple is a copy (a move of a value into another place).
#include "tuple.h"

// @ 0x10069170 layout
int __fastcall NColMdIsCopyInstr(Tuple *t)
{
    unsigned op = t->opcode;
    if (op <= 0x327) {
        if (op >= 0x326)
            return 1;
        if (op < 0x13b)
            return 0;
        if (op <= 0x13d)
            return 1;
        if (op <= 0x141)
            return 0;
        if (op <= 0x143)
            return 1;
        if (op == 0x154 || op == 0x159)
            return ((unsigned)t->type.bits & 0x1f000) == 0x5000;
        return 0;
    }
    if (op < 0x32a)
        return 0;
    if (op <= 0x32b)
        return 1;
    if (op == 0x33e || op == 0x342)
        return ((unsigned)t->type.bits & 0x1f000) == 0x5000;
    return 0;
}
