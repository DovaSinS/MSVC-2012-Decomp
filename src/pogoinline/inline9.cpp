// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// @ 0x10210360 open    schedule: /O1 coalesces the 64-bit count accumulation differently and caches the entry list pointer
void __fastcall PogoInlineDecodeAllEntries(tagFUNC *f, tagBLOCKLIST **out, unsigned long *p)
{
    tagSYMBOL *sym = *(tagSYMBOL **)f;
    void *db = *(void **)((char *)sym->field_8 + 0x2f0);
    void *h = PogoDbLookupId(sym->id, 0xfffff, *(void **)db);

    tagBV *bv = FbvCreate((tagMEMPOOL)9); // MEMPOOL_9 = 9, from tls_0xdc48
    *out = 0;
    tagBLOCKLIST *list = 0;
    __int64 total = 0;
    unsigned long hi = 0;

    tagPGDPARTIALINLINEESRECORD *rec = (tagPGDPARTIALINLINEESRECORD *)PogoDbReadPartialInlinees(h);
    for (; rec; rec = (tagPGDPARTIALINLINEESRECORD *)PogoDbReadPartialInlinees(0)) {
        unsigned branch = *(unsigned *)((char *)rec + 8);
        if (branch == (unsigned)-1)
            break;
        tagBLOCK *blk = PogoInlineEntryBlockFromBranchNum(0, 0, branch);
        list = PogoInlineAddEntryBlock(list, bv, blk, *(int *)((char *)rec + 0xc), &hi);
        total += *(int *)((char *)rec + 0xc);
    }

    tagBLOCK *end = PogoInlineEntryBlockFromBranchNum(0, 0, 0);
    __int64 full = PogoGetProfileCount(*(int **)((char *)f + 8), 0);
    *out = PogoInlineAddEntryBlock(list, bv, end, (long)(full - total), &hi);
    BvFreePbv(bv);
}
