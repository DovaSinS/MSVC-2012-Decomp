#include "fleet/pogo_s021.h"

// Reverse the condition of a conditional branch and remember it in its probe data.
// @ 0x10207d70 open other: the original loads the inverse table with movzx, the build uses an 8-bit mov al
void __fastcall PogoTupReverseCBranch(Tuple *t)
{
    tagPOGOBRANCHPROBE *p = (tagPOGOBRANCHPROBE *)t->field_28;
    if (p) {
        if (PogoBranchInverted(t))
            p->field_15 = TupCCInverse[t->condition & 0x1f];
        else
            p->field_15 = TupCCReverse[t->condition & 0x1f];
    }
}
