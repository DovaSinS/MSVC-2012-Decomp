// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// @ 0x1020fb20 exact
int __fastcall PogoInlineBusyTest(__int64 a, __int64 b, double c)
{
    double d = (double)b * 100.0 / (double)a;
    return d >= c;
}
