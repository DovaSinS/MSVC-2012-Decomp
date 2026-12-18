// Intrinsic write types and argument bit patterns.
#include "fleet/bgi_s029.h"

// @ 0x101c8690 open regalloc: the original uses ecx as the return-value pointer throughout and reads the tuple from edx, folding the result stores into the shared epilogue; the build swaps the arguments (ecx=tuple, edx=result) and emits separate returns
TupleType __fastcall IntrinsicWriteType(Tuple *t)
{
    TupleType result;
    unsigned opcode = t->word48;
    if (opcode == 0x2b1) {
        result.bits = t->type.bits;
        return result;
    }
    if (opcode > 0x2b5) {
        if (opcode <= 0x2b7) {
            result.bits = t->type.bits;
            return result;
        }
        if (opcode == 0x31c) {
            result.bits = t->type.bits;
            return result;
        }
        if (opcode == 0x748) {
            result.bits = g_103e79a0;
            return result;
        }
    }
    if (!(t->type.bits & 0xfff)) {
        result.bits = g_103e79b0;
        return result;
    }
    result.bits = g_103e79a4;
    return result;
}
