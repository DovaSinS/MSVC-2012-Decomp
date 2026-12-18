// Rewriting pseudo-registers and split global registers.
#include "fleet/color_main.h"

// @ 0x101baf40 open other: walks symbol lists rewriting pseudo-registers into real ones with per-type dispatch; source shape not yet found
void __fastcall RewriteAsReal(tagFUNC *func)
{
    (void)func;
}

// @ 0x101bb100 open other: rewrites split global registers through a block list with complex per-instruction updates; source shape not yet found
void __fastcall RewriteSplitGlobregs(tagFUNC *func, tagCOBLOCKLIST *block, tagBV *bv)
{
    (void)func; (void)block; (void)bv;
}

// @ 0x101b82a0 open other: corrects dead bits by walking defs and clearing masks across the function; source shape not yet found
void __fastcall CorrectDeadBits(tagFUNC *func, GLOBREGLASS_ENUM cls)
{
    (void)func; (void)cls;
}
