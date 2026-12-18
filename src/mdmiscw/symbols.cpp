// Symbol helpers in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

// @ 0x101f6260 open frame: the original aligns esp to 8 and tail-merges the failure path
void WvmAllocUnrefLocal(tagSYMBOL *sym)
{
    unsigned char *s = (unsigned char *)sym;
    if (s[0x34] != 1)
        return;
    if ((s[0x3f] & 0xe) != 2)
        return;
    if (s[0x35] == 0x26)
        return;
    if (*(unsigned *)(s + 0x20) & 0x800)
        return;
    tagSYM *be = (tagSYM *)SSGetBESym(sym);
    if (!be)
        be = (tagSYM *)SymMakeUserVar(sym);
    if (*(unsigned char *)((char *)be + 8) != 4)
        return;
    int addr_taken = (s[0x36] >> 5) & 1;
    to_be_emitted(sym, addr_taken);
    WvmAllocLocal(be);
}
