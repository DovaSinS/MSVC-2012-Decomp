// Contiguity check for vectorised memory accesses.
#include "vect.h"

bool __fastcall VECT_VectorizeMemoryAccess(Tuple *a, Tuple *b, bool *contiguous);

struct ContigInfo {
    char field_0[0x30];
    unsigned char field_30;
};

// @ 0x101750c0 open other: profile-driven block placement keeps the false blocks cold, which stops the setcc fold and yields xor/inc instead
bool __fastcall VECT_ContiguousMemoryAccess(Tuple *a, Tuple *b)
{
    bool contiguous;
    if (!VECT_VectorizeMemoryAccess(a, b, &contiguous))
        return false;
    if (!contiguous)
        return false;
    ContigInfo *info = (ContigInfo *)a->field_14;
    if (info->field_30 != 0)
        return false;
    return true;
}
