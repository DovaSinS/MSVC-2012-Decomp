// Whether a definition tuple can be folded into its use.
#include "tuple.h"

// @ 0x10066310 open layout: the opcode test chain has a cold tail (0x326..0x342) and shared return blocks with short jumps; the plain build keeps every return inline and uses setcc, 175 bytes instead of 127
int __fastcall NColMdIsFoldableDef(Tuple *t)
{
    unsigned op = t->opcode;
    if (op > 0x159) {
        if (op < 0x326)
            return 0;
        if (op == 0x326 || op == 0x327 || op == 0x32a)
            return 1;
        if (op == 0x33e || op == 0x342)
            return 2;
        return 0;
    }
    if (op == 0x159)
        return 2;
    if (op == 0x114) {
        Tuple *src = t->src;
        return (src->kind == 5 && (((unsigned short)t->type.bits) & 0xfff) == 8) ? 1 : 0;
    }
    if (op <= 0x13a)
        return 0;
    if (op <= 0x13d) {
        Tuple *src = t->src;
        return src->kind == 1 ? 0 : 1;
    }
    if (op == 0x154)
        return (((unsigned short)t->type.bits) & 0xfff) < 0x10 ? 1 : 0;
    if (op == 0x142)
        return 1;
    return 0;
}
