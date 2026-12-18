// Combining induction variables: the wrapper, the candidate walk and the search over pairs.
#include "tuple.h"

struct tagLOOP;
struct tagFUNC;
struct tagGOPTLIST;

struct IVCombineData {
    Tuple *field_0;
    Tuple *field_4;
    Tuple *field_8;
    Tuple *field_c;
    unsigned char kindCommon;
    unsigned char kindConst;
    unsigned char field_12[6];
    unsigned char changed;                  // +0x18
    unsigned char field_19[7];
};

bool __fastcall LoptCombineInductionVariablesCommonBase(tagLOOP *loop, tagFUNC *func,
    IVCombineData &a, IVCombineData &b, bool flag);
bool __fastcall LoptCombineInductionVariablesConstantDiff(tagLOOP *loop, tagFUNC *func,
    IVCombineData &a, IVCombineData &b, bool flag);

// The state the walk keeps while it looks for a pair of induction variables to combine.
extern __declspec(thread) tagGOPTLIST *tls_ddc0;   // candidates
extern __declspec(thread) tagGOPTLIST *tls_ddc4;   // scratch tuples
extern __declspec(thread) tagGOPTLIST *tls_ddc8;
extern __declspec(thread) tagGOPTLIST *tls_ddcc;
extern __declspec(thread) long tls_ddd0;
extern __declspec(thread) long tls_ddd4;
extern __declspec(thread) void *tls_dd88;         // the function being optimised

tagGOPTLIST *__fastcall LoptFindCandidates(tagLOOP *loop, int limit);
void __fastcall LoptCalcClear();
Tuple *__fastcall LoptGetCandidate();
Tuple *__fastcall LoptGetScratch();
void __fastcall LoptAddCandidate(Tuple *t);
void __fastcall LoptAddScratch(Tuple *t);
int __fastcall GoptListCount(tagGOPTLIST *list);

// @ 0x10159a80 open other: the original keeps func in edx across the first helper call (whole-program knowledge that the callee preserves edx); plain source reloads both ecx and edx
bool __fastcall LoptCombineInductionVariables(tagLOOP *loop, tagFUNC *func,
    IVCombineData &a, IVCombineData &b, bool flag)
{
    bool found = LoptCombineInductionVariablesCommonBase(loop, func, a, b, flag);
    if (found)
        return found;
    return LoptCombineInductionVariablesConstantDiff(loop, func, a, b, flag);
}

unsigned char __fastcall LoptCombineInductionVariables(tagLOOP *loop, tagFUNC *func);
