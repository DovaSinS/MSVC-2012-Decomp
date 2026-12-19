// Combining two induction variables: the test on the common base first, then the one on a constant difference
// (ivcombine_t020.cpp has the function open). The whole-program build is what lets the second call find `func`
// still in edx, as in the original: the first callee's body is in this file, and it leaves edx alone.
// build: ltcg
#include "tuple.h"

struct tagLOOP;
struct tagFUNC;

struct IVCombineData {
    Tuple *field_0;
    Tuple *field_4;
    Tuple *field_8;
    Tuple *field_c;
};

bool __fastcall LoptCombineInductionVariablesCommonBase(tagLOOP *loop, tagFUNC *func, IVCombineData &a, IVCombineData &b, bool flag);
bool __fastcall LoptCombineInductionVariablesConstantDiff(tagLOOP *loop, tagFUNC *func, IVCombineData &a, IVCombineData &b, bool flag);

// A stand-in for LoptCombineInductionVariables's sake with the callee's meaning, not the original's code (422
// bytes; loopiv.cpp has it open). What matters is which registers it leaves alone: it works on the loop in ecx
// and comes back with edx as it got it.
__declspec(noinline) bool __fastcall LoptCombineInductionVariablesCommonBase(tagLOOP *loop, tagFUNC *func, IVCombineData &a, IVCombineData &b, bool flag)
{
    unsigned bits = (unsigned)loop >> 5;
    return flag && (bits & 1) != 0 && a.field_0 == (Tuple *)func && b.field_0 != 0;
}

// Can the two induction variables be combined? The common base decides, and when they have none, whether their
// difference is a constant.
// @ 0x10159a80 exact
bool __fastcall LoptCombineInductionVariables(tagLOOP *loop, tagFUNC *func, IVCombineData &a, IVCombineData &b, bool flag)
{
    bool found = LoptCombineInductionVariablesCommonBase(loop, func, a, b, flag);
    if (!found)
        found = LoptCombineInductionVariablesConstantDiff(loop, func, a, b, flag);
    return found;
}
