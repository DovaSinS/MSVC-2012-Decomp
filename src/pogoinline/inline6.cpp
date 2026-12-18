// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// @ 0x10211480 open    frame: /O1 rounds the FBVNEXTPOS local to a 0x10 or 0x18 frame, never 0x14; register order differs
int __fastcall PogoInlineRmdrPathTooShort(tagFLOWGRAPH *fg, tagBLOCK *b, int n)
{
    tagBV *bv = (tagBV *)b->field_a4;
    int sum = 0;
    int extra = 0;
    FBVNEXTPOS pos;
    unsigned bit = FbvNextEx(bv, &pos);
    while (bit != (unsigned)-1) {
        tagBLOCK *blk;
        if ((int)bit < b->field_b8)
            blk = FgFindBlockInGraph(fg, bit);
        else
            blk = FgFindBlock2(bit, b);
        if (!blk)
            assert(g_1003c9a0, 0x68e);
        if (PogoInlineBadRmdrBlock(blk))
            return 1;
        sum += *(unsigned short *)*(void **)((char *)blk + 0x24);
        bit = FbvNextEx(0, &pos);
    }
    return sum <= n + extra;
}
