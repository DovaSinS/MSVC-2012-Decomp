// Split-point insertion and subsumption.
#include "fleet/color_main.h"

// @ 0x101b9240 open other: computes initial split points across a function with a large nested loop structure; source shape not yet found
tagBV *__fastcall InitialSplitPoints(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *a, int b)
{
    (void)func; (void)cls; (void)a; (void)b; return 0;
}

// @ 0x101ba150 open other: inserts split points through a large multi-stage pass over symbols and blocks; source shape not yet found
tagBV *__fastcall InsertSplitPoints(tagFUNC *func, tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *a, tagBV *b, tagBV *c, int d)
{
    (void)func; (void)sym; (void)cls; (void)a; (void)b; (void)c; (void)d; return 0;
}

// @ 0x101b9970 open other: inserts additional splits by walking conflict sets across a function; source shape not yet found
void __fastcall InsertAdditionalSplits(tagFUNC *func, tagBV *a, tagBV *b)
{
    (void)func; (void)a; (void)b;
}

// @ 0x101b9d50 open other: inserts a single additional split with symbol-specific logic; source shape not yet found
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *bv)
{
    (void)sym; (void)bv;
}
