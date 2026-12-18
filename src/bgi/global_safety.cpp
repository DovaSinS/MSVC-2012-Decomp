// Global symbol safety candidate test.
#include "fleet/bgi_s029.h"

// @ 0x101c6d00 open other: the original calls strncmp through the import thunk (needs // build: ltcg) which the plain build does not; and it uses xor/inc for the success return instead of neg/sbb/neg
int __fastcall GlobalIsUnsafeCandidate(tagSYMBOL *sym)
{
    unsigned char x = sym->b3f >> 1 & 7;
    if (x == 2)
        return 0;
    if (x != 6)
        return 1;
    unsigned char c = sym->b35;
    if (!c)
        return 1;
    if (c != 0x24)
        return 0;
    if (sym->flags_20 & 0x1400000)
        return 0;
    if (FeSymIsReadOnly(sym))
        return 0;
    if (!sym->name)
        return 1;
    if (!strncmp_prefix(sym->name, g_10027ec4, 13))
        return 0;
    return 1;
}
