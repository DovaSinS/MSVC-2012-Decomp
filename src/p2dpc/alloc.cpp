// build: /EHs-c-
#include "fleet/p2dpc_s016.h"

namespace PointsToAnalysis {
    struct AddrOf {
        AddrOf();
        char pad[8];
        static void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
    };
}

// @ 0x10226940 open inline: the build expands the array-constructor loop; the original calls the ??_H helper
PointsToAnalysis::AddrOf *__fastcall sub_10226940(unsigned n)
{
    return new PointsToAnalysis::AddrOf[n];
}
