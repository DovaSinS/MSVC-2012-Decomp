// Analyze call sites of a function for profile annotation.
#include "pogo.h"

#pragma pack(push, 1)

struct tagFUNC {
    char unused;
};

// @ 0x10217a30 open
// other: inspects each call tuple, consults PogoGetVCallSymbol and the inline attributes, then
// records branch and call counts; the exact decision tree is not reconstructed here.
void __fastcall PogoPrepAnalyzeCallSites(tagFUNC *func)
{
    (void)func;
}

#pragma pack(pop)
