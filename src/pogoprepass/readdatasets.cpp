// Read all profile data sets for a function.
#include "pogo.h"

#pragma pack(push, 1)

struct tagFUNC {
    char unused;
};

// @ 0x10219670 open
// other: reads datasets from the database, allocates and clears each PGD dataset and annotates
// it onto the flow graph; the exact loop and the database call order are not reconstructed here.
void __fastcall PogoPrepReadDataSets(tagFUNC *func)
{
    (void)func;
}

#pragma pack(pop)
