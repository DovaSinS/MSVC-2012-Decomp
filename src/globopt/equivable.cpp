// Whether two tuple types are equivalable for the optimiser.
#include "tuple.h"

// @ 0x10196ba0 open layout: the original keeps a second b-base-type test block before the shared return; the build tail-merges it
unsigned char __fastcall GoptEquivable(TupleType a, TupleType b)
{
    if (a.bits == b.bits)
        return 1;
    unsigned ab = (a.bits >> 12) & 0x1f;
    if (((1u << ab) & 0x1e) != 0) {
        unsigned bb = (b.bits >> 12) & 0x1f;
        if (((1u << bb) & 0x1e) != 0) {
            if ((a.bits & 0xfff) < (b.bits & 0xfff))
                return 0;
            return 1;
        }
        if (bb == 6 || bb == 7)
            return !((a.bits & 0xfff) < (b.bits & 0xfff));
        return 0;
    }
    if (ab == 6 || ab == 7)
        return (a.bits & 0xfff) >= (b.bits & 0xfff);
    return 0;
}
