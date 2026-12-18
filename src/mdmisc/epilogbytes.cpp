// Predict whether a register save can reuse epilogue bytes.
#include "tuple.h"

struct DstInfo { char gap[0x20]; int size; };

// Returns the number of bytes that can be saved.
// @ 0x101a0b20 open regalloc: the compiler picks ebx for t and edi/ecx for the two range tests, not edi/ecx/edx as in the original
int __fastcall MdmWillSaveEpilogBytes(Tuple *t, unsigned long delta)
{
    int v = t->src->field_38;
    int fits = (unsigned)(v + 0x80) <= 0xff;
    int fitsDelta = (unsigned)(v - (int)delta + 0x80) <= 0xff;

    if (t->opcode == 0x141) {
        int size = ((DstInfo *)t->dst->field_28)->size;
        if (size >= 0x98)
            return 4;
        if (!fitsDelta)
            return 3;
        if (fits)
            return 3;
        return 3;
    }
    if (!fitsDelta)
        return 4;
    if (!fits)
        return 0;
    if (fitsDelta != fits)
        return 3;
    return 1;
}
