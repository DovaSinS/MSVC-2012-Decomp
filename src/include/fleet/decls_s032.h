// src/cgintrin/decls.h as fleet session s032 wrote it; its files build with this one
// Declarations of the helpers, named by their public symbols or by address where none exists.
#pragma once
#include "fleet/tuple_s032.h"

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; operator T() const { return value; } };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcfc;
extern __declspec(thread) int tls_dcf4;
extern unsigned g_103fa5c4, g_103fa5c8, g_103fa5cc, g_103fa5e4, g_103fa5e8, g_103fa5ec, g_103fa608;

struct tagSYM;
struct tagSYMBOL;

typedef void (__fastcall *CgiInsertion)(Tuple *, Tuple *);

Tuple *sub_10093630(unsigned opcode, TupleType type, Tuple *a, Tuple *b, CgiInsertion fn, Tuple *where);  // MakeBinary
void CgiTransferPAS(Tuple *to, Tuple *from);
Tuple *sub_1004d7a0(unsigned opcode, CgiInsertion fn, Tuple *where, TupleType type);  // MakeInstr
Tuple *sub_1004d7a0(unsigned long opcode, TupleType type, CgiInsertion fn, Tuple *where);  // MakeInstr, in its public argument order
Tuple *sub_1014df50(unsigned opcode, CgiInsertion fn, Tuple *where, TupleType type);  // MakeInstrNoSrc
Tuple *sub_1014df50(unsigned opcode, TupleType type, Tuple *a, CgiInsertion fn, Tuple *where);
Tuple *sub_100da230(unsigned opcode, TupleType type, Tuple *src, Tuple *dst, CgiInsertion fn, Tuple *where);  // MakeUnary
Tuple *sub_10102860(unsigned opcode, TupleType type, Tuple *src, CgiInsertion fn, Tuple *where);  // MakeUnaryNoDst (opcode in ecx, type in edx, then src/fn/where on stack)
Tuple *sub_101ac8c0(unsigned opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c, CgiInsertion fn, Tuple *where);  // MakeTernary
Tuple *sub_10044d70(unsigned opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e, CgiInsertion fn, Tuple *where);  // MakeMultiSrc
Tuple *sub_100b0030(unsigned reg, TupleType type);  // MakePhysReg
Tuple *sub_10150fa0(unsigned reg, TupleType type);  // MakePhysRegTmpReg
Tuple *sub_10150fa0(TupleType type);
Tuple *sub_100bb850(unsigned opcode);  // MakeExcept
Tuple *sub_100bb850(unsigned long opcode, TupleType type);  // MakeExcept, in its public argument order
Tuple *sub_10047d60(unsigned mask);  // Tuple::MakeSymSet (actually MakeSymSet is Tuple member)
Tuple *sub_100ae7a0(TupleType type, __int64 value);  // MakeIntConst
Tuple *sub_100cec10(TupleType type);  // MakeTmpVar
Tuple *sub_1014d2c0(unsigned opcode, TupleType type, CgiInsertion fn, Tuple *where);  // MakeTmpInstrNoSrc
Tuple *sub_100cf500(unsigned opcode, TupleType type, tagSYM *sym);  // MakeSym
Tuple *sub_10099320(unsigned opcode, TupleType type, tagSYM *lo, tagSYM *hi);  // MakeReg
Tuple *sub_100643e0(unsigned opcode, TupleType type, tagSYM *base, __int64 offset, Tuple *index, unsigned scale, unsigned segment, unsigned disp);  // MakeIndir

void sub_100db600(Tuple *where, Tuple *t);          // Tuple::InsertAfter
void sub_10111510(Tuple *where, Tuple *t);          // Tuple::InsertBefore
Tuple *sub_100bebc0(Tuple *instr, Tuple *src);      // Tuple::AppendSrc
Tuple *sub_100bfc70(Tuple *instr, Tuple *dst);      // Tuple::AppendDst
Tuple *sub_100dacf0(Tuple *t, int pool);            // Tuple::Copy
Tuple *sub_100b8ab0(Tuple *t, Tuple *dst);          // Tuple::UnlinkDst
Tuple *sub_100da710(Tuple *t);                      // Tuple::UseLeaf
Tuple *sub_10099400(Tuple *t, int on);              // Tuple::Volatilize
void sub_10186340(Tuple *t);                        // Tuple::SwapSrcs

Tuple *sub_10046c20(TupleType type);                // LoMakeTmpVarReg
Tuple *sub_10153fe0(Tuple *base, Tuple *opr, TupleType type, TupleType result);  // LoForceOprToType
unsigned sub_10146e50(Tuple *t);                    // LoMOVorLEA
void sub_10150610(Tuple *result, Tuple *val, Tuple *unused);  // LoAssignResult

tagSYM *sub_10066c50(tagSYM *reg, tagSYM *scratch, int regno, int sub);  // RegGetSubReg
unsigned sub_10153c00(Tuple *t);                    // MscGetSrcPasIndex
unsigned sub_10153c20(Tuple *t);                    // MscGetDstPasIndex
int sub_101d60d0(Tuple *t, int);                   // MscMoveFMA3Src3

Tuple *sub_1024a8a0(Tuple *a, TupleType type, Tuple *b, int);  // CgiGenIndirectionResult
Tuple *sub_1024f950(Tuple *instr, Tuple *result);   // CgiVmInstrGenerateDst
Tuple *sub_1024b4e0(unsigned opcode, TupleType type, Tuple *a, Tuple *b);  // CgiLoadPrecolored
Tuple *sub_1024ad20(Tuple *a, Tuple *b, Tuple *c, TupleType type);  // CgiIncAddGS
Tuple *sub_1024fdd0(Tuple *instr, Tuple **args);    // CgiWriteCR

tagSYM *SymMakeUserVar(tagSYMBOL *sym);
void SymMakeEquiv(tagSYM *dst, tagSYM *src, TupleType type, unsigned, __int64);
void SymSetSyDef(tagSYM *sym, Tuple *t);

#define MakeInstr sub_1004d7a0
#define MakeInstrNoSrc sub_1014df50
#define MakeBinary sub_10093630
#define MakeUnary sub_100da230
#define MakeUnaryNoDst sub_10102860
#define MakeTernary sub_101ac8c0
#define MakeMultiSrc sub_10044d70
#define MakePhysReg sub_100b0030
#define MakePhysRegTmpReg sub_10150fa0
#define MakeExcept sub_100bb850
#define MakeSymSet sub_10047d60
#define MakeIntConst sub_100ae7a0
#define MakeTmpVar sub_100cec10
#define MakeTmpInstrNoSrc sub_1014d2c0
#define MakeSym sub_100cf500
#define MakeReg sub_10099320
#define MakeIndir sub_100643e0
#define InsertAfter sub_100db600
#define InsertBefore sub_10111510
#define AppendSrc sub_100bebc0
#define AppendDst sub_100bfc70
#define Copy sub_100dacf0
#define UnlinkDst sub_100b8ab0
#define UseLeaf sub_100da710
#define Volatilize sub_10099400
#define SwapSrcs sub_10186340
#define LoMakeTmpVarReg sub_10046c20
#define LoForceOprToType sub_10153fe0
#define LoMOVorLEA sub_10146e50
#define LoAssignResult sub_10150610
#define RegGetSubReg sub_10066c50
#define MscGetSrcPasIndex sub_10153c00
#define MscGetDstPasIndex sub_10153c20
#define MscMoveFMA3Src3 sub_101d60d0
#define CgiGenIndirectionResult sub_1024a8a0
#define CgiVmInstrGenerateDst sub_1024f950
#define CgiLoadPrecolored sub_1024b4e0
#define CgiIncAddGS sub_1024ad20
#define CgiWriteCR sub_1024fdd0
