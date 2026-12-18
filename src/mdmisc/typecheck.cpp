// Can a managed type be held in a register?
#include "tuple.h"

struct TlsFlags {
    char gap[0x123f4];
    int flag;                                       // +0x123f4
};
extern __declspec(thread) TlsFlags tls_flags;

// @ 0x100e0170 open regalloc: bits/base land in the opposite registers and the final test uses setcc instead of a branch
unsigned char __fastcall TyMdCanEnReg(TupleType type)
{
    unsigned bits = type.bits;
    unsigned base = bits >> 12;
    base &= 0x1f;
    if (base != 6 && base != 7)
        return 0;
    unsigned low = bits & 0xfff;
    if (low == 0 || low > 8)
        return 0;
    if (low & (low - 1))
        return 0;
    if (!tls_flags.flag)
        return 1;
    return 0;
}
