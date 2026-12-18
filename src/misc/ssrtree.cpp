// SSR tree helpers in misc.obj.
#include "fleet/tuple_s057.h"

struct tagBV {
    int field_0;
    unsigned char kind;                             // 4
};
struct tagSSRTREE;
enum tagMEMPOOL { Mempool_8 = 8 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);       // ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z
void __fastcall SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *bv); // ?SsrTreePopulateBvSyms@@YIXPAUtagSSRTREE@@PAUtagBV@@@Z
int __fastcall SbvIsSubset(tagBV *a, tagBV *b);      // ?SbvIsSubset@@YIHPAUtagBV@@0@Z
void __fastcall SbvFree(tagBV *bv);                  // ?SbvFree@@YIXPAUtagBV@@@Z

// @ 0x101d6cd0 exact
int __fastcall SsrTreeFindTreeInTree(tagSSRTREE *a, tagSSRTREE *b)
{
    tagBV *x = BvAllocPbv(Mempool_8);
    x->kind = 8;
    tagBV *y = BvAllocPbv(Mempool_8);
    y->kind = 8;
    SsrTreePopulateBvSyms(a, x);
    SsrTreePopulateBvSyms(b, y);
    int result = SbvIsSubset(x, y);
    SbvFree(x);
    SbvFree(y);
    return result;
}
