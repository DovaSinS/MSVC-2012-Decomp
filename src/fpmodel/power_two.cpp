// build: ltcg /Ob1
#include "real_tuple.h"

// Only the fraction bits participate in the test.
// @ 0x101ab3e0 open 96% regalloc: the single path clears ecx for a shared or instead of ending in or eax,0
unsigned char FPMIsPowTwo(Tuple *tuple)
{
    union {
        float single;
        unsigned word;
        double wide;
        unsigned __int64 bits;
    } value;
    unsigned __int64 fraction;
    if (tuple->Size() == 4) {
        _FMrt_r4(&tuple->real, &value.single);
        fraction = value.word & 0x7fffff;
    } else {
        value.wide = tuple->real.value;
        fraction = value.bits & 0xfffffffffffffULL;
    }
    if (fraction)
        return 0;
    return 1;
}
