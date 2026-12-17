// Read a flow graph from the profile database.
#include "pogo.h"

#pragma pack(push, 1)

struct tagFLOWGRAPH {
    char unused;
};

// @ 0x10219be0 open
// other: reads the flow graph and its info records from the database, builds the block/arc lists
// with FgInitialize / GrInsertNode / GrAddEdge and caches the result; the exact sequence of
// PogoDb calls and the error paths are not reconstructed here.
tagFLOWGRAPH *__fastcall PogoPrepReadFG(void)
{
    return 0;
}

#pragma pack(pop)
