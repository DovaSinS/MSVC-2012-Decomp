// Creating and freeing the whole-program pointer analysis.
#include "ip-analysis.h"

// @ 0x101cd050 exact
_WPAANALYSIS *__fastcall CreateWpaAnalysis()
{
    _WPAANALYSIS *a = (_WPAANALYSIS *)getmem(MPOOL_WPA, sizeof(_WPAANALYSIS));
    tagBV *bv = BvAllocPbv(MPOOL_WPA);
    bv->pool = MPOOL_WPA;
    a->bv = bv;
    return a;
}

// @ 0x101cd070 exact
void __fastcall FreeWpaAnalysis(_WPAANALYSIS *a)
{
    if (a->bv) {
        SbvFree(a->bv);
        a->bv = 0;
    }
}
