// Adding a bit vector to the PAS/bit-vector pairs.
#include "internal.h"

struct tagPASBVPAIR {
    unsigned field_0;
    tagBV *field_4;
    tagPASBVPAIR *next;
};

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvOr(tagBV *dst, tagBV *src);
void SbvCopy(tagBV *dst, tagBV *src);
tagPASBVPAIR *ItfFindPasBvPairByPas(tagPASBVPAIR *list, unsigned pas);

// @ 0x101cc7d0 open regalloc: identical code and block order, but the build saves ecx where the original saves esi
tagPASBVPAIR *ItfAddBvToPasBvPairs(tagPASBVPAIR *list, unsigned pas, tagBV *bv, tagMEMPOOL pool)
{
    tagPASBVPAIR *pair = ItfFindPasBvPairByPas(list, pas);
    if (!pair) {
        tagPASBVPAIR *fresh = (tagPASBVPAIR *)getmem(8, 12);
        fresh->field_0 = pas;
        fresh->next = list;
        tagBV *bits = BvAllocPbv(tagMEMPOOL_8);
        *(unsigned char *)((char *)bits + 4) = 8;
        fresh->field_4 = bits;
        SbvCopy(bits, bv);
        return fresh;
    }
    SbvOr(pair->field_4, bv);
    return list;
}
