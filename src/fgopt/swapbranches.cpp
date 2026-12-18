#include "tuple.h"

#pragma pack(push, 1)
struct BranchInfo {
    char pad_0[0x37];
    Tuple *target;                 // 0x37
};
#pragma pack(pop)

// @ 0x1018eaa0 exact
void __fastcall FgInvertAndSwapBranches(Tuple *a, Tuple *b)
{
    Tuple *aTarget = ((BranchInfo *)a->src->field_24)->target;
    Tuple *bTarget = ((BranchInfo *)b->src->field_24)->target;
    Tuple::InvertCBranch(a);
    Tuple::ReplaceBranchTarget(a, bTarget, 0);
    Tuple::ReplaceBranchTarget(b, aTarget, 0);
}
