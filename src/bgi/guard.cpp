// Creating guard symbols for the buffer-overflow checks.
#include "fleet/bgi_s029.h"

// @ 0x101c6b60 open regalloc: the original loads g_10027f28 with a plain mov after pushing the alignment and swaps edx/ecx around the calls; the build loads it as a dword out of a zeroed base and keeps the pointer in edi across both calls
void __fastcall CreateGuardSymbols(tagFUNC *fn, struct _tag_NSYMLIST *list)
{
    int alignment = *(int *)list;
    if ((unsigned)alignment <= 0x10)
        alignment = 0x10;
    else
        alignment = MaxAlignment(list);
    tagSYMBOL *s = CreateGuardSymbol(fn, g_10027f28, 0, alignment);
    InsertSymbol(list, s);
    s = CreateGuardSymbol(fn, g_10027f38, 0, alignment);
    InsertSymbolTail(list, s);
}
