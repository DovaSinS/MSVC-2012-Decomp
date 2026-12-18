// Printing the start and end of a function in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4650 open regalloc: the build reloads the current-symbol pointer from TLS at each use; the original keeps it in a register
void __fastcall WvmMdFuncEnd(tagFUNC *func)
{
    LiSetColumn(0);
    tls_98a0 += LiPrint(g_1003b148);
    tagSYMBOL *sym = tls_dd24;
    LiPrintFeSym(sym);
    LiMdWvmUndnameComment(sym, 1);
    tls_98a0 = 0;
    LiPrint(szNewline);
    tls_98a0 += LiPrint(g_1003afdc);
    LiSetColumn(8);
    tls_98a0 += LiPrint(g_1003b150);
    TupleType t = p2type(sym->argType, sym->flags3b & 0x1f, 0, 0);
    unsigned bits = t.bits;
    unsigned kind = (bits >> 12) & 0x1f;
    int value = (kind == 6 || kind == 7) ? sym->argType : (bits & 0xfff);
    TupleType a;
    a.bits = bits;
    tls_98a0 += LiPrint(WvmMdGetType(a, value, (sym->flags3b & 0x1f) == 0xc));
    tls_98a0 = 0;
    LiPrint(szNewline);
}

// @ 0x101f4370 open other: the function is too large to reproduce byte-exactly from plain source
void __fastcall WvmMdFuncBegin(tagFUNC *func)
{
}
