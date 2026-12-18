// Loop hoisting and block-splitting helpers.
#include "fleet/color_main.h"

// @ 0x101b9090 open other: loop membership test and bit-vector checks with a conditional hoist into the preheader; source shape not yet found
int __fastcall HoistOutOfLoop(tagLOOP *loop, Tuple *t, tagSYM *sym, tagFUNC *func)
{
    (void)loop; (void)t; (void)sym; (void)func; return 0;
}

// @ 0x101baab0 open other: recomputes live ranges from def/use chains with conditional branches on symbol types; source shape not yet found
void __fastcall NewLiveRanges(tagSYM *sym)
{
    (void)sym;
}

// @ 0x101b6cd0 open other: single-block splitting with recursive descent through instruction lists; source shape not yet found
int __fastcall BlockSplitsOne(tagSYM *sym, tagBLOCK *block, tagBV *bv, int a, tagBV *b)
{
    (void)sym; (void)block; (void)bv; (void)a; (void)b; return 0;
}
