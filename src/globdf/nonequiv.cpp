// Global data-flow: compute the user symbols whose base values are not equivalent.
struct tagBV {
    unsigned word;               // +0
    unsigned lo;                 // +4
    unsigned hi;                 // +8
    tagBV *next;                 // +0xc
};

struct BitPos {
    tagBV *bv;                   // -0x20 relative storage
    unsigned lo;                 // -0x18
    unsigned hi;                 // -0x1c
};

struct Global {
    unsigned char pad[4];
    void **bitmap;               // +4
    unsigned char pad2[0x3b];
    void *setA;                  // +0x40
    void *setB;                  // +0x44
};

struct Item {
    unsigned base;               // +0x20
    unsigned delta;              // +0x24
    unsigned count;              // +0x28
};

enum tagMEMPOOL;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall SbvAlloc(tagBV *like);
int __cdecl SbvNextEx(void *set, BitPos *pos);

extern unsigned BIT_masks[];
extern unsigned BIT_clear_masks[];
extern unsigned g_100013b4[];
extern unsigned g_100011b4[];

extern __declspec(thread) unsigned char tls_0[0xdf00];

static __forceinline void SetResultBit(tagBV *result, unsigned pos)
{
    unsigned word = pos & ~0x3f;
    unsigned bit = pos & 0x3f;
    tagBV **link = &result;
    while (*link && (*link)->word < word)
        link = &(*link)->next;
    if (!*link || (*link)->word != word) {
        tagBV *fresh = SbvAlloc(result);
        fresh->word = word;
        fresh->next = *link;
        *link = fresh;
    }
    (*link)->lo |= BIT_masks[bit * 2];
    (*link)->hi |= g_100013b4[bit * 2];
}

static __forceinline void ClearIterBit(BitPos *pos, unsigned posValue)
{
    unsigned bit = posValue & 0x3f;
    pos->lo &= BIT_clear_masks[bit * 2];
    pos->hi &= g_100011b4[bit * 2];
}

// @ 0x1009ba10 open other: the two SbvNextEx passes and the base/delta comparisons are steered by the profile, which puts several comparison arms in cold blocks; the ordinary build keeps them together
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL pool)
{
    (void)pool;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    unsigned char *tls = tls_0;
    Global *glob = *(Global **)(tls + 0x11534);

    BitPos posA = {0};
    int n = SbvNextEx(glob->setA, &posA);
    while (n != -1) {
        unsigned idx = (unsigned)n & 0x1f;
        unsigned wordIdx = (unsigned)n >> 5;
        Item *list = *(Item **)glob->bitmap[wordIdx];
        Item *item = (Item *)((unsigned char *)list + 0xc + idx * 0x64);

        if (item->base == item->delta)
            ClearIterBit(&posA, (unsigned)n);
        else if (posA.lo || posA.hi) {
            unsigned bit = (unsigned)n & 0x3f;
            SetResultBit(result, bit);
            ClearIterBit(&posA, (unsigned)n);
        }
        n = SbvNextEx(glob->setA, &posA);
    }

    BitPos posB = {0};
    n = SbvNextEx(glob->setB, &posB);
    while (n != -1) {
        unsigned idx = (unsigned)n & 0x1f;
        unsigned wordIdx = (unsigned)n >> 5;
        Item *list = *(Item **)glob->bitmap[wordIdx];
        Item *item = (Item *)((unsigned char *)list + 0xc + idx * 0x64);

        if (item->base == item->delta)
            ClearIterBit(&posB, (unsigned)n);
        else if (posB.lo || posB.hi) {
            unsigned bit = (unsigned)n & 0x3f;
            SetResultBit(result, bit);
            ClearIterBit(&posB, (unsigned)n);
        }
        n = SbvNextEx(glob->setB, &posB);
    }

    return result;
}
