// Approximate fixed-scale multiply and divide of two 64-bit operands.
#include "fleet/tuple_s012.h"

extern unsigned __fastcall PosOfHighBit(unsigned __int64 v);

// @ 0x10042440 open regalloc: the original spills the smaller operand to [ebp-4]/[ebp+0xc] and the shift to [ebp+0x14]; ours uses [ebp+0xc]/[ebp+0x14] and [ebp-4]
unsigned __int64 __fastcall ApproxMulDiv(unsigned __int64 a, unsigned __int64 b, unsigned __int64)
{
    if (!a || !b)
        return 0;
    if (a < b) {
        unsigned __int64 t = a;
        a = b;
        b = t;
    }
    unsigned int pa = PosOfHighBit(a);
    unsigned int pb = PosOfHighBit(b);
    unsigned int sum = pa + pb;
    if (sum <= 62)
        return (a * b) / 100000000u;
    unsigned int shift = (sum - 61) >> 1;
    if (shift > pb)
        return ~0ull;
    unsigned __int64 prod = (a >> shift) * (b >> shift);
    unsigned int n = shift + shift;
    while (n) {
        if ((prod >> 63) != 0)
            return ~0ull;
        prod += prod;
        --n;
    }
    return prod / 100000000u;
}
