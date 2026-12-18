// Fixed trip count tests of the loop unroller (lur.obj).
#include "lur.h"

extern "C" __int64 __stdcall allrem(long aLo, long aHi, __int64 b);

struct LurTrip { char pad_0[0x30]; int lo; int hi; };

// @ 0x10172e60 open  other: source matches all but the compiler's choice of `test reg,reg` here where the original uses `cmp reg,esi` against the returned zero value, and one `mov eax,esi` scheduling
int __fastcall LurDivisableFixedTrip(tagLOOP *loop, int n)
{
    int divisible = 0;
    LurTrip *t = (LurTrip *)loop->lur;
    int lo = t->lo;
    int hi = t->hi;
    if (divisible == lo && divisible == hi)
        return divisible;
    if (allrem(lo, hi, (__int64)n) == 0)
        divisible = 1;
    return divisible;
}
