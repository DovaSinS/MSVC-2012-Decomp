// Printing a call signature in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4a10 open regalloc: the build computes the base type in eax and reloads the type bits from memory; the original keeps the bits live in eax and computes the base type in ecx, also saving ebx in the prologue
void __fastcall WvmMdPrintCallsig(tagCALLSIGNATURE *sig)
{
    tls_98a0 += LiPrint(g_1003b2b0, 0x44);
    unsigned bits = sig->returnType;
    unsigned kind = (bits >> 12) & 0x1f;
    int value = (kind == 6 || kind == 7) ? sig->field_10 : (bits & 0xfff);
    TupleType t;
    t.bits = bits;
    tls_98a0 += LiPrint(g_10028320, WvmMdGetType2(t, value));
    tls_98a0 += LiPrint(g_1002bb2c);
    for (int i = 0; i < sig->count; i++) {
        unsigned abits = sig->args[i].typeBits;
        unsigned akind = (abits >> 12) & 0x1f;
        int avalue = (akind == 6 || akind == 7) ? sig->args[i].typeValue : (abits & 0xfff);
        TupleType a;
        a.bits = abits;
        tls_98a0 += LiPrint(g_10028320, WvmMdGetType2(a, avalue));
    }
    tls_98a0 += LiPrint(g_1002853c);
}
