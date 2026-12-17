// Add static (compile-time) information to a flow graph from its call-graph node.
#include "pogo.h"

#pragma pack(push, 1)

// @ 0x1021a0f0 open
// other: walks tuples of each function and records static instruction counts into the graph;
// the exact field offsets and tuple traversal are not reconstructed here.
void __fastcall PogoPrepStaticInfo(tagCALLGRAPHNODE *cg, tagFLOWGRAPH *fg)
{
    (void)cg;
    (void)fg;
}

#pragma pack(pop)
