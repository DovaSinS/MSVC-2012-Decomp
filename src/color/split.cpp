// Splitting and folding of global registers.
#include "fleet/color_main.h"

// @ 0x101b6ad0 open other: two bit-vector set differences feed a block walk with several symbol-type conditional branches and split-point creation; source shape not yet found
void __fastcall BlockSplits(tagBLOCK *block, tagSYM *sym, tagBV *bv)
{
    (void)block; (void)sym; (void)bv;
}

// @ 0x101b7640 open other: builds a chain of split globalregs with per-instruction gen/kill recomputation and liveness updates; source shape not yet found
void __fastcall ColProcessSplitGlobregs(tagFUNC *func, tagBV *bv, int flag)
{
    (void)func; (void)bv; (void)flag;
}

// @ 0x101b8c80 open other: two symbol walks and a scan of a thread-local table of 0x400 entries, with assert paths and conditional clearing of copy properties; source shape not yet found
void __fastcall FoldTooCheapDefs(tagFUNC *func, tagBV *bv)
{
    (void)func; (void)bv;
}
