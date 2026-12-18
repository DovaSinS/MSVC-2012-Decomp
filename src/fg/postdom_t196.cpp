// Post-dominator sets, one bit per block.
#include <string.h>

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

enum tagMEMPOOL : int;

struct tagBV {
    BitWord *words;
    int pool : 8;
    unsigned bitCount : 24;
};

struct tagARC {
    tagARC *nextOut;                 // +0
    void *field_4;
    void *field_8;
    struct tagBLOCK *destination;    // +0xc
};

struct tagBLOCK {
    tagBLOCK *next;                  // +0
    tagBLOCK *field_4;               // +4
    void *field_8;                   // +8
    tagARC *outgoing;                // +0xc
    char field_10[0x90];
    tagBV *bv_a0;                    // +0xa0
    char field_a4[4];
    tagBV *bv_a8;                    // +0xa8
    char field_ac[0xc];
    int number;                      // +0xb8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;            // +8
};

extern __declspec(thread) unsigned long tls_dc50;

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall FbvSetAll(tagBV *bv, unsigned long bits);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall BvFreePbv(tagBV *bv);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline int testBit(const tagBV *bv, unsigned long bit)
{
    const BitWord *w = bv->words;
    return (w[bit >> 6] & BIT_masks[bit & 63]) != 0;
}

static __forceinline void setAllBits(tagBV *bv, unsigned long bits)
{
    BitWord *w = bv->words;
    unsigned count = (bits + 63) >> 6;
    unsigned base = 0;
    if (--count) {
        w[0] = ~(BitWord)0;
        memcpy(w + 1, w, count * sizeof(BitWord));
        w += count + 1;
        base = (count + 1) << 6;
    }
    unsigned rem = bits - base;
    if (rem == 64)
        *w = ~(BitWord)0;
    else if (rem) {
        for (unsigned i = 0; i < rem; ++i) {
            unsigned bit = (i + base) & 63;
            w[0] |= BIT_masks[bit];
        }
    }
}

static __forceinline void andBits(tagBV *dst, const tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out &= *in;
        ++out;
        ++in;
    } while (--count);
}

static __forceinline void setBit(tagBV *bv, unsigned long bit)
{
    BitWord *w = bv->words;
    w[bit >> 6] |= BIT_masks[bit & 63];
}

static __forceinline int equalBits(const tagBV *a, const tagBV *b)
{
    unsigned ca = a->bitCount >> 8, cb = b->bitCount >> 8;
    if (ca != cb)
        return 0;
    unsigned n = (ca + 63) >> 6;
    const BitWord *wa = a->words, *wb = b->words;
    for (unsigned i = 0; i < n; ++i)
        if (wa[i] != wb[i])
            return 0;
    return 1;
}

static __forceinline void copyBits(tagBV *dst, const tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out++ = *in++;
    } while (--count);
}

static __forceinline void clearBit(tagBV *bv, unsigned long bit)
{
    BitWord *w = bv->words;
    w[bit >> 6] &= BIT_clear_masks[bit & 63];
}

// @ 0x1006ebd0 open inline: the original inlines a variable-size memcpy as rep movsd and profile-places its cold blocks; this build emits a memcpy call and keeps source order
void FgFindPostDominators(tagFUNC *func)
{
    unsigned long bits = tls_dc50;
    tagBLOCK *exit = func->graph->last;
    exit->bv_a0 = FbvCreate((tagMEMPOOL)2, bits);
    FbvSetBit(exit->bv_a0, 0);

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)2);
        bv->bitCount = bits;
        bv->words = (BitWord *)getmem(2, ((bits + 63) >> 6) * 8);
        bv->pool = (tagMEMPOOL)2;
        b->bv_a0 = bv;
        if (b != exit && testBit(exit->bv_a8, b->number))
            FbvSetAll(bv, bits);
    }

    tagBV *scratch = FbvCreate((tagMEMPOOL)2, bits);
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = exit->field_4; b; b = b->field_4) {
            setAllBits(scratch, tls_dc50);
            for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut)
                andBits(scratch, arc->destination->bv_a0);
            setBit(scratch, b->number);
            if (!equalBits(scratch, b->bv_a0)) {
                copyBits(b->bv_a0, scratch);
                changed = 1;
            }
        }
    } while (changed);

    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        clearBit(b->bv_a0, b->number);

    BvFreePbv(scratch);
}
