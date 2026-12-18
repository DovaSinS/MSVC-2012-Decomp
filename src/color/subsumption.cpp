// Subsumption, recalculation, and spilling.
#include "fleet/color_main.h"

// 0x101bc2a0 SubsumeGlobregs: takes a pointer-to-member-function whose mangling differs between compiler versions (P8... vs QA...); cannot produce the original's symbol name
void __fastcall SubsumeGlobregs(tagFUNC *func, tagBV * (tagFUNC::*method)())
{
    (void)func; (void)method;
}

// @ 0x101bc640 open other: subsumes pseudo-registers through a def list with type-specific branches; source shape not yet found
void __fastcall SubsumePseudos(tagFUNC *func, tagDEFLIST *deflist)
{
    (void)func; (void)deflist;
}

// @ 0x101bc990 open other: attempts to recalculate liveness for a symbol with a long conditional sequence; source shape not yet found
void __fastcall TryToRecalc(tagSYM *sym)
{
    (void)sym;
}

// @ 0x101bbb10 open other: computes spill costs across the function with multiple nested passes; source shape not yet found
void __fastcall Spillcosts(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *bv)
{
    (void)func; (void)cls; (void)bv;
}

