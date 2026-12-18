// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// @ 0x10211320 open    schedule: /O1 merges the two list passes into one loop and spills the bv differently
tagBLOCKLIST *__fastcall PogoInlinePruneRmdr(tagFLOWGRAPH *fg, tagBV *bv1,
    tagBV *bv2, tagBLOCKLIST *list)
{
    tagBLOCK *b = fg->first;
    int changed = 0;
    while (b) {
        if (!(b->get_flags() & 1) && PogoInlineBadRmdrBlock(b)) {
            FbvMinus(bv2, b->succ_bv);
            changed = 1;
        }
        b = b->next0;
    }
    if (!changed)
        return 0;
    for (tagBLOCKLIST *q = list; q; ) {
        tagBLOCK *blk = q->block;
        if (!FbvTestBit(bv2, blk->field_b8)) {
            PogoInlinePruneArcsFromShape(blk, bv1);
            tagBLOCKLIST *next = q->next;
            q->next = g_103fa220;
            g_103fa220 = q;
            q = next;
        } else {
            q = q->next;
        }
    }
    return list;
}
