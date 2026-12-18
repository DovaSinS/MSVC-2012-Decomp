// Lowering: correcting a relative condition code for a NaN comparison.
#include "tuple.h"

extern const unsigned char TupCCReverse[];

// @ 0x10186360 forced 0,1,2,5,6,7,3,4
unsigned char __fastcall LoCorrectRelativeCCForNanCompare(unsigned char cc, Tuple *t, bool b)
{
    if (!b) {
        if (cc == 8 || cc == 0xa) {
            Tuple::SwapSrcs(t);
            cc = TupCCReverse[cc];
        }
    } else if (cc == 7 || cc == 9) {
        Tuple::SwapSrcs(t);
        cc = TupCCReverse[cc];
    }
    return cc;
}
