#include "fleet/pogo_s021.h"

// Force a branch status onto a probe.
// @ 0x10207380 open frame: the original adds a push/pop ecx pair for stack alignment, the build does not
void __fastcall PogoSetBranchStatusDammit(tagPROBEINFO *pi, POGOBRANCHSTATUS status)
{
    if (pi->field_10 <= 2) {
        tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(pi);
        if (info)
            info->status = status;
        else
            PogoAddBranchStatus(pi->callsite, pi->field_8, pi->field_14,
                                (POGOBRANCHTYPE)pi->field_10, status, 0);
    }
}
