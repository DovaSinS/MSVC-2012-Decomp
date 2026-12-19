enum tagMEMPOOL { POOL_22 = 0x22 };
struct tagBV {
    int field_0;
    unsigned char pool;
};
extern tagBV *g_103f33dc;
extern int g_103f33d4;
extern int g_103f33d8;
extern char g_103f33e0[];
extern char g_103f34e8[];
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFreeList(tagBV *bv);
namespace TypeSystem {

// Sets the type system's options to their defaults.
// @ 0x100f7b60 exact
void SetDefaultConfiguration()
{
    g_103f33d4 = 1;
    g_103f33d8 = 0;
    g_103f33e0[0] = 0;
    g_103f34e8[0] = 0;
    if (g_103f33dc) {
        SbvFreeList(g_103f33dc);
    } else {
        tagBV *bv = BvAllocPbv(POOL_22);
        bv->pool = POOL_22;
        g_103f33dc = bv;
    }
}
}
