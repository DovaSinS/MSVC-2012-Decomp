// Loop classification.
#include "lur.h"

enum lurClassTag { LCT_None = 0 };
enum LUR_ANALYSIS_RESULT { LAR_None = 0 };

extern int __fastcall LurSimplePreprocessDo(tagLOOP *loop);
extern int __fastcall LurDetermineDoUnrollAmount(tagLOOP *loop, __int64 a, __int64 b, __int64 c,
                                                  int *d, int *e, int *f, int *g);
extern void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop);
extern void __fastcall LurCacheUnrollInfo(tagLOOP *loop, int a, int b, __int64 c, __int64 d,
                                          __int64 e, int *f, int *g, int *h, int *i);
extern int __fastcall LurDeterminePeel(tagLOOP *loop);
extern int __fastcall LurTupleCountOfLoop(tagLOOP *loop);
extern int __fastcall FgInArcCount(tagBLOCK *block);
extern int __fastcall LurCanonicalBottomTestedWithAnalysis(tagLOOP *loop, Tuple *t,
                            unsigned char flags, LUR_ANALYSIS_RESULT *result);
extern Tuple *__fastcall LurDeriveTestFromSsa(tagLOOP *loop, Tuple *t);
extern int __fastcall LurLinearTest(tagLOOP *loop, Tuple *t, __int64 *value);
extern void __fastcall LurObtainSecondaryIvs(tagLOOP *loop);
extern void __fastcall LurSecondaryIvPositions(tagLOOP *loop);
extern int __fastcall LurMultipleExits(tagLOOP *loop);
extern int __fastcall LurReductionsPresent(tagLOOP *loop);
extern int __fastcall LurNothingToRename(tagLOOP *loop);

// @ 0x100869c0 open  other: needs the exact unroll-amount interface and the profiled block order
int __fastcall LurClassifyDo(tagLOOP *loop, __int64 a, __int64 b, __int64 c)
{
    LurSimplePreprocessDo(loop);
    int n = 0, e = 0, s = 0, t = 0;
    int amount = LurDetermineDoUnrollAmount(loop, a, b, c, &n, &e, &s, &t);
    if (!amount)
        return 0;
    if (loop->next == 0)
        LurReplaceShiftsByRotates(loop);
    if (amount < 0) {
        LurCacheUnrollInfo(loop, amount, t, b, c, a, &n, &e, &s, &t);
        return 0;
    }
    if (amount == 1 || amount == 2) {
        int peel = LurDeterminePeel(loop);
        ((int *)loop->lur)[5] = peel;
        LurCacheUnrollInfo(loop, amount, t, b, c, a, &n, &e, &s, &t);
        return 1;
    }
    if (LurTupleCountOfLoop(loop) * amount > 500)
        return 0;
    LurCacheUnrollInfo(loop, amount, t, b, c, a, &n, &e, &s, &t);
    return 1;
}

// @ 0x10088700 open  other: needs TLS state and the profiled block order
lurClassTag __fastcall LurClassifyLoop(tagLOOP *loop, __int64 *result)
{
    result[0] = result[1] = 0;
    if (loop->flags_4c & 1)
        return (lurClassTag)15;
    if (loop->flags_4c & 4)
        return (lurClassTag)14;
    if (FgInArcCount(loop->header) != 2)
        return (lurClassTag)12;
    LUR_ANALYSIS_RESULT analysis;
    Tuple *test = *(Tuple **)((char *)loop->latch + 0x20);
    if (!LurCanonicalBottomTestedWithAnalysis(loop, *(Tuple **)((char *)test + 0x18), 1, &analysis))
        return (lurClassTag)13;
    Tuple *t = LurDeriveTestFromSsa(loop, *(Tuple **)((char *)test + 0x18));
    if (!t || t->prev != t)
        return (lurClassTag)13;
    if (!LurLinearTest(loop, t, result))
        return (lurClassTag)13;
    LurObtainSecondaryIvs(loop);
    LurSecondaryIvPositions(loop);
    if (LurMultipleExits(loop))
        return (lurClassTag)3;
    if (LurReductionsPresent(loop))
        return (lurClassTag)13;
    LurObtainSecondaryIvs(loop);
    LurSecondaryIvPositions(loop);
    return (lurClassTag)(LurNothingToRename(loop) ? 2 : 5);
}

int __fastcall LurCanonicalBottomTestedWithAnalysis(tagLOOP *loop, Tuple *t, unsigned char flags, LUR_ANALYSIS_RESULT *result);
