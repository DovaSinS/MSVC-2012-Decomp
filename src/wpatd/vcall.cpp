// Creating the virtual-call-table symbol.
#include "wpatd.h"

// @ 0x101ed0b0 open schedule: the original loads the second newseg argument after the pushes and moves the section store later; the build hoists both
void __fastcall PogoCreateVCallTableSymbol(int key)
{
    unsigned long k = newkey();
    char *secname = g_100163a4;
    tagSYMBOL *seg = newseg(g_10016750, secname, k, 4, 1);
    seginit(seg);
    *(int *)((char *)seg + 0x43) = 8;
    tagSYMBOL *sym = newsym((tagSSR_TYPE)1, (tagMEMPOOL)4);
    unsigned int flags = (unsigned int)key << 3;
    sym->field_20 |= 0x2080;
    sym->field_1c = flags;
    unsigned int b = sym->field_3b & 0xfffffe23;
    unsigned char c = sym->field_3f & 0xf9;
    sym->section = g_1003a668;
    sym->seg = seg;
    sym->field_3b = b | 0x23;
    sym->field_3f = c | 8;
    SSSetKey(sym, newkey());
    symadd(sym, 0);
}
