// build: ltcg /Ob1
#include "real_tuple.h"

// @ 0x100f5150 forced 0,2,3,4,1; frame align pad
void MscRoundFloatToSize(Tuple *tuple)
{
    if (tuple->Size() == 4) {
        s_realt *real = &tuple->real;
        float value;
        _FMrt_r4(real, &value);
        real->value = value;
        real->precision = 4;
    } else if (tuple->Size() == 8) {
        tuple->real.precision = 8;
    }
}
