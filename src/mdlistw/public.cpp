// Printing public symbols in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f5a90 open other: the original reserves one unused stack slot with push ecx / pop ecx; no plain source form produces it
void __fastcall WvmMdPrintPublicEntry(tagSYMBOL *symbol)
{
    tagMDOPTIONS *opts = tls_850;
    if (symbol->module == opts) {
        tls_98a0 += LiPrint(g_1003afc0);
        LiSetColumn(8);
        LiPrintFeSym(symbol);
        LiMdWvmUndnameComment(symbol, 1);
        tls_98a0 = 0;
        LiPrint(szNewline);
    }
}

// @ 0x101f5930 open schedule: conditions and output order differ from the compiled source
void __fastcall WvmMdPrintPublic(tagSYMBOL *symbol)
{
    if (symbol->module != tls_850)
        return;
    if (!(symbol->flags36 & 1) || (symbol->flags36 & 4))
        return;
    if (symbol->kind != 1 || (symbol->flags3b & 0xf) != 1)
        return;
    tls_98a0 += LiPrint(g_1003afc0);
    LiSetColumn(8);
    LiPrintFeSym(symbol);
}
