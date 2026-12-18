// Main coloring and register choice.
#include "fleet/color_main.h"

// @ 0x101b7110 open other: assigns physical registers to symbols by walking conflict bit-vectors with cost heuristics; source shape not yet found
void __fastcall ChoosePhysReg(tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *bv)
{
    (void)sym; (void)cls; (void)bv;
}

// @ 0x101b7c60 open other: the main coloring loop with multiple sub-passes and per-symbol decisions; source shape not yet found
void __fastcall Color(tagFUNC *func)
{
    (void)func;
}

// @ 0x101b7860 open other: spills a pseudo-register with a long sequence of liveness updates and block rewrites; source shape not yet found
void __fastcall ColSpill(tagFUNC *func, tagSYM *sym)
{
    (void)func; (void)sym;
}
