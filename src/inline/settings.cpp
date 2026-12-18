// The user-tunable inline heuristics, copied into the compiler's constant block.
#include "fleet/tuple_s012.h"

struct tagINLINECONSTS {
    int f0, f4, f8, fc;
    int f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;
    int f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c;
    char pad_70[0x84 - 0x70];
    int f84, f88, f8c, f90, f94, f98, f9c, fa0, fa4, fa8, fac, fb0, fb4, fb8;
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; operator T() const { return value; } };
typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;

extern Setting InlSizeLimitUsr, InlSpeedLimitUsr, InlFoldCmpSpeedWeightUsr, InlFoldInLoopCmpSpeedWeightUsr;
extern Setting InlOneCallSizeAdj1Usr, InlOneCallSizeAdj2Usr, InlOneCallSizeAdj3Usr, InlOneCallSizeAdj4Usr;
extern Setting InlFewCallSizeAdjUsr, InlUserInlineSizeAdjUsr, InlMaxLoopSizeAllowedUsr;
extern Setting InlConstArgSpeedWeightUsr, InlCodeAddrArgSpeedWeightUsr, InlDataAddrArgSpeedWeightUsr;
extern Setting InlInlinedPureFunctionWeightUsr, InlNoBranchSizeAdjUsr, InlLoopDenomUsr, InlDenomUsr;
extern Setting InlNewInnerLoopNumerUsr, InlNewInnerLoopDenomUsr, InlNewOuterLoopNumerUsr, InlNewOuterLoopDenomUsr;
extern Setting InlNewLoopWeightingUsr, InlCRMaxUsr;
extern Setting InlRPUnknownHighUsr, InlLifeTimesUnknownMaxUsr, InlRPNonLeafCalleeAdjUsr;
extern Setting InlRPInline2GloboptAdjUsr, InlRPInline2GloboptLoopAdjUsr, InlLifeTimesCriticalUsr;
extern Setting InlLifeTimesMonsterDenomUsr, InlLifeTimesFactorUsr, InlLifeTimesFactor2Usr;
extern Setting InlRPCriticalUsr, InlRPMonsterDenomUsr, InlRPFactorUsr, InlRPFactor2Usr;
extern Setting InlNumLinesDbgLimitUsr;
extern Setting EmitIDRefProcSym;

// @ 0x100fc1d0 exact
void __fastcall InlInitUsrSetting(tagINLINECONSTS *p)
{
    p->f0 = InlSizeLimitUsr;
    p->f4 = InlSpeedLimitUsr;
    p->f8 = InlFoldCmpSpeedWeightUsr;
    p->fc = InlFoldInLoopCmpSpeedWeightUsr;
    p->f2c = InlOneCallSizeAdj1Usr;
    p->f30 = InlOneCallSizeAdj2Usr;
    p->f34 = InlOneCallSizeAdj3Usr;
    p->f38 = InlOneCallSizeAdj4Usr;
    p->f40 = InlFewCallSizeAdjUsr;
    p->f48 = InlUserInlineSizeAdjUsr;
    p->f5c = InlMaxLoopSizeAllowedUsr;
    p->f60 = InlConstArgSpeedWeightUsr;
    p->f68 = InlCodeAddrArgSpeedWeightUsr;
    p->f64 = InlDataAddrArgSpeedWeightUsr;
    p->f6c = InlInlinedPureFunctionWeightUsr;
    p->f4c = InlNoBranchSizeAdjUsr;
    p->f10 = InlLoopDenomUsr;
    p->f14 = InlDenomUsr;
    p->f18 = InlNewInnerLoopNumerUsr;
    p->f1c = InlNewInnerLoopDenomUsr;
    p->f20 = InlNewOuterLoopNumerUsr;
    p->f24 = InlNewOuterLoopDenomUsr;
    p->f28 = InlNewLoopWeightingUsr;
    p->f3c = InlCRMaxUsr;
    p->f84 = InlRPUnknownHighUsr;
    p->f88 = InlLifeTimesUnknownMaxUsr;
    p->f8c = InlRPNonLeafCalleeAdjUsr;
    p->f90 = InlRPInline2GloboptAdjUsr;
    p->f94 = InlRPInline2GloboptLoopAdjUsr;
    p->f98 = InlLifeTimesCriticalUsr;
    p->f9c = InlLifeTimesMonsterDenomUsr;
    p->fa0 = InlLifeTimesFactorUsr;
    p->fa4 = InlLifeTimesFactor2Usr;
    p->fa8 = InlRPCriticalUsr;
    p->fac = InlRPMonsterDenomUsr;
    p->fb0 = InlRPFactorUsr;
    p->fb4 = InlRPFactor2Usr;
    if (EmitIDRefProcSym)
        p->fb8 = InlNumLinesDbgLimitUsr;
    else
        p->fb8 = 0x7fffffff;
}
