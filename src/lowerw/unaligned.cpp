// Tuple alignment query in lowerw.obj.
#include "fleet/lowerw_s007.h"

// @ 0x10183160 forced 0,5,6,1,2,3,4~
int __fastcall WvmIsUnaligned(TupleType type, int n)
{
    int t = (int)(type.bits & 0xfff);
    if ((t << 3) > (n << 3)) {
        if (n > 0) {
            if (n <= 2)
                return 1;
            if (n == 4)
                return 1;
        }
    }
    return 0;
}
