// Liveness computation over blocks.
#include "fleet/color_main.h"

// @ 0x101b80e0 open other: walks a block list accumulating gen/kill bit-vectors and testing them against block liveness; source shape not yet found
void __fastcall ComputeNewLiveness(tagCOBLOCKLIST *a, tagCOBLOCKLIST *b, int c)
{
    (void)a; (void)b; (void)c;
}

// @ 0x101b8620 open other: builds gen/kill sets by walking instructions and propagating globalreg masks; source shape not yet found
int __fastcall CreateGenAndKill(tagCOBLOCKLIST *block, tagBV *bv)
{
    (void)block; (void)bv; return 0;
}

// @ 0x101b8990 open other: flags split appearances across a function's blocks with nested bit-vector walks; source shape not yet found
void __fastcall FlagSplitAppears(tagFUNC *func, tagCOBLOCKLIST *block)
{
    (void)func; (void)block;
}
