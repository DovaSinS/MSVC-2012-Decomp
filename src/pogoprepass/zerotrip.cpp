// Combine zero-trip counts in a flow graph.
#include "pogo.h"

#pragma pack(push, 1)

struct tagFLOWGRAPH {
    char unused;
};

// @ 0x10218450 open
// other: the function walks the graph's blocks and arcs folding duplicate zero-trip counts into
// their dominating arcs; the exact traversal order and the count representation are not known
// well enough to reach byte equality within the ten-try budget.
int __fastcall PogoPrepCombineZeroTripCounts(tagFLOWGRAPH *fg)
{
    (void)fg;
    return 0;
}

#pragma pack(pop)
