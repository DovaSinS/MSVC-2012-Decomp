// Segment definition and end listing. The callbacks live in the per-thread
// dispatch table; returning a symbol unchanged means it is not ours to print.
#include "fleet/list_s050.h"

// @ 0x101d00b0 exact
tagSYMBOL *LiPrintSegDef(tagSYMBOL *sym, int)
{
    if (!sym) return tls_989c;
    if (sym->segment != tls_850) return sym;
    return tls_98a4->segdef(sym, 0);
}

// @ 0x101d00f0 exact
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *sym)
{
    if (sym) {
        tagSYMBOL *seg = sym->segment;
        if (seg != tls_850 && seg) return sym;
    }
    return tls_98a4->segend(sym);
}
