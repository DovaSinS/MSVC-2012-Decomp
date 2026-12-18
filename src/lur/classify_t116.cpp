// LurClassifyReduction: classify a reduction by its allowable unroll amounts.

#include "lur.h"

int __fastcall LurDetermineReductionUnrollAmount(tagLOOP *loop, __int64 a, __int64 b, __int64 c, int *out, int *v, int *w, int *x);
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop);
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, ...);

// layout: the three calls and the comparison of the unroll amount with the supplied values are complete, but the
// build keeps the four out-parameters on the stack in a different order and does not emit the original's `and
// [ebp-8],0` initialisation first; the two success epilogues are also shared.
// @ 0x101a0170 open layout: the out-parameter order and shared success epilogues differ
int __fastcall LurClassifyReduction(tagLOOP *loop, __int64 a, __int64 b, __int64 c)
{
    int v = 0, w = 0, x = 0, y = 0;
    int amount = LurDetermineReductionUnrollAmount(loop, a, b, c, &v, &w, &x, &y);
    LurReplaceShiftsByRotates(loop);
    if (amount > 0) {
        if (amount == (int)a && (int)b == (int)c)
            return 1;
        if ((a | b | c) == 0)
            return 1;
        return 0;
    }
    if (amount < 2) {
        LurCacheUnrollInfo(loop, amount, a, b, c, v, w, x, y, 0, 0, 0, 0, 20);
        return 0;
    }
    return 0;
}
