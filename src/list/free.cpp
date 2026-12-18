// Free functions of the assembly lister.
#include "fleet/list_s050.h"

// @ 0x101cf130 exact
void LiPrintEnd()
{
    void *f = g_103e7f54;
    if (f) fclose((FILE *)f);
    f = ListingBufferSpillFile;
    if (f) fclose((FILE *)f);
}

// @ 0x101ce530 exact
char *LiAlignToSz(int kind)
{
    switch (kind) {
    case 1: return g_100286f0;
    case 2: return g_100286f8;
    case 4: return g_10028700;
    default: return g_10028728;
    }
}

// @ 0x101d0a20 exact
char *MdGetSegName(tagSYMBOL *sym)
{
    char *name = list_segnamestring(sym);
    if (memcmp(name, g_10016660, 6) == 0)
        return g_10028310;
    if (name[0] == '.') name++;
    return name;
}
