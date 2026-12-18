// Printing a local-slot symbol in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f5eb0 open regalloc: the build reloads the current symbol and type bits; the original keeps them in registers
void __fastcall WvmMdPrintSlotLocal(tagSYMBOL *symbol)
{
    if (!(symbol->flags36 & 1) || symbol->kind != 1 || ((symbol->count >> 1) & 7) != 1)
        return;
    tls_98a0 += LiPrint(g_1003afdc);
    LiSetColumn(8);
    TupleType t = p2type(symbol->argType, symbol->flags3b & 0x1f, 0, 0);
    unsigned bits = t.bits;
    unsigned kind = (bits >> 12) & 0x1f;
    int value = (kind == 6 || kind == 7) ? symbol->argType : (bits & 0xfff);
    TupleType a;
    a.bits = bits;
    tls_98a0 += LiPrint(g_1003b13c, WvmMdGetType(a, value, (symbol->flags3b & 0x1f) == 0xc));
    LiSetColumn(8);
    tls_98a0 += LiPrint(g_1003b12c, symbol->sectStart, list_namestring(symbol));
    if (symbol->flags & 0x2000000) {
        LiSetColumn(8);
        tls_98a0 += LiPrint(g_1003b134);
        WvmMdPrintSig(ModGetCorSig(symbol, 0), 0);
        tls_98a0 = 0;
        LiPrint(szNewline);
    }
    LiMarkSymListed(symbol);
}
