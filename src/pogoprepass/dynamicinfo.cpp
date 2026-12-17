// Annotate a data set with dynamic profile information.
#include "pogo.h"

#pragma pack(push, 1)

// @ 0x10218ce0 open
// other: reads the database, opens each function and merges its dynamic counts into the data set;
// the sequence of PogoDb calls and the merge loop depend on struct layouts not reconstructed here.
void __fastcall PogoPrepDynamicInfoDataSet(tagCALLGRAPHNODE *cg, tagPOGODATASET *ds)
{
    (void)cg;
    (void)ds;
}

#pragma pack(pop)
