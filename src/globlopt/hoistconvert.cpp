// Recognizing a conversion whose source and destination make it hoistable.
#include "tuple.h"

struct ConvSym {
    char field_0[0x18];
    int field_18;
    int field_1c;
};

// @ 0x10193a60 open regalloc: the original keeps t in edx, one in ebx and src in esi; the build uses esi, edx and edi and merges the second kind test into a block.
unsigned char __fastcall LoptIsHoistableConvertCandidate(Tuple *t)
{
    int flag = 1;
    if (t->opcode != 0x514)
        return 0;
    unsigned bits = flag << ((t->type.bits >> 12) & 0x1f);
    if (!(bits & 0x1e))
        return 0;
    Tuple *src = t->src;
    bits = flag << ((src->type.bits >> 12) & 0x1f);
    if (!(bits & 0x1e))
        return 0;
    bits = flag << src->kind;
    if (!(bits & 6))
        return 0;
    bits = flag << src->kind;
    if (!(bits & 6))
        return 0;
    if (((ConvSym *)src->sym)->field_18)
        return 0;
    Tuple *dst = t->dst;
    bits = flag << dst->kind;
    if (!(bits & 6))
        return 0;
    if (!((ConvSym *)dst->sym)->field_1c)
        return 0;
    return (unsigned char)flag;
}
