// Annotate a flow graph with profile data.
#include "pogo.h"

#pragma pack(push, 1)

struct tagFLOWGRAPH {
    char unused;
};

// @ 0x10217eb0 open
// other: propagates profile counts through the graph (PogoFgPropagateCountsRegion), annotates
// branches and value ops, and frees the temporary dominance/reachability information; the exact
// call order and block traversal are not reconstructed here.
void __fastcall PogoPrepAnnotateFlowGraph(tagFLOWGRAPH *fg)
{
    (void)fg;
}

#pragma pack(pop)
