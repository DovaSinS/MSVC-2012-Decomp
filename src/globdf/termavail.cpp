// Global data-flow: tear down the gen/kill bit vectors of available expressions.
struct tagBV {
    tagBV *next;                                // 0x0, free-list link
    signed char pool;                           // 0x4
};

void __fastcall SbvFreeList(tagBV *bv);

extern __declspec(thread) unsigned char tls_0[0xdf00];
#define DD64 (*(tagBV **)(tls_0 + 0xdd64))
#define DD68 (*(tagBV **)(tls_0 + 0xdd68))
#define DD6C (*(tagBV **)(tls_0 + 0xdd6c))
#define FREELIST(i) (*(tagBV **)(tls_0 + 0x5c8 + (i) * 4))

#define RELEASE(ptr) do {                       \
    tagBV *bv = (ptr);                          \
    if (bv) {                                   \
        SbvFreeList(bv);                        \
        int idx = (signed char)bv->pool;        \
        bv->next = FREELIST(idx);               \
        FREELIST(idx) = bv;                     \
    }                                           \
} while (0)

// @ 0x1009cc30 exact
void __fastcall GdfTermGenKillForAvail(unsigned char flag)
{
    if (!flag) {
        RELEASE(DD64);
        RELEASE(DD68);
        RELEASE(DD6C);
    }
    DD64 = 0;
    DD68 = 0;
    DD6C = 0;
}
