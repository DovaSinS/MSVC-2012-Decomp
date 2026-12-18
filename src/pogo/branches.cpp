// build: ltcg
#include "fleet/pogo_s021.h"

// Preserved across the call in the caller: this body touches ecx and eax only.
__declspec(noinline) int __fastcall PogoIsProbeableLoopBranch(Tuple *t)
{
    tagPOGOBRANCHPROBE *p = (tagPOGOBRANCHPROBE *)t->field_28;
    int n = *(int *)((char *)p + 0x10);
    if (n > 2)
        return 0;
    if (*(char *)((char *)p + 0x14))
        return 0;
    return n == 0;
}

// Whether a zero-trip loop branch is known dead from the profile.
// @ 0x10207ee0 open other: the final if/else is folded into neg;sbb;inc eax, the original branches to the shared return 0
int __fastcall PogoZTripBranchIsDead(Tuple *t)
{
    tagPOGOBRANCHINFO *info;
    if (PogoIsProbeableLoopBranch(t)
        && (info = PogoLookupBranchInfoFromData(
                ((tagPOGOBRANCHPROBE *)t->field_28)->callsite,
                ((tagPOGOBRANCHPROBE *)t->field_28)->probeId, 1,
                ((tagPOGOBRANCHPROBE *)t->field_28)->type))) {
        if (PogoBranchStatusIsLive(*(POGOBRANCHSTATUS *)((char *)info + 0xc)))
            return 0;
        return 1;
    }
    return 0;
}
