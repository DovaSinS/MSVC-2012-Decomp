// Declarations of lowerw.obj helpers, written to match their public (mangled) names.
#pragma once
#include "fleet/lowerw_s007.h"

struct tagCALLSIGNATURE;
struct tagCALLDESCR;
struct tagOOHASH;
struct tagOONODE;
struct tagCILMETASCOPE;
struct tagBLOCK;

enum tagSSR_TYPE { SSR_NONE = 0 };
enum tagMEMPOOL { MEMPOOL_NONE = 0 };
enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

// lowerw.obj
void __fastcall WvmLoInit(tagFUNC *);
void __fastcall WvmLoPreprocess(tagFUNC *);
void __fastcall WvmLoTerm(tagFUNC *);
void __fastcall WvmLoStatement(tagFUNC *, Tuple *);
void __fastcall WvmMoveTuple(Tuple *);
void __fastcall WvmLoLabel(Tuple *);
void __fastcall WvmLoEntry(tagFUNC *, Tuple *);
void __fastcall WvmLoExit(tagFUNC *, Tuple *);
void __fastcall WvmLoOperand(tagFUNC *, Tuple *);
void __fastcall WvmLoUnary(tagFUNC *, Tuple *);
void __fastcall WvmLoCall(tagFUNC *, Tuple *);
void __fastcall WvmLoBranch(tagFUNC *, Tuple *);
void __fastcall WvmLoIntrin(tagFUNC *, Tuple *);
void __fastcall WvmLoMoveOpcode(tagFUNC *, Tuple *);
void __fastcall WvmLoBinary(tagFUNC *, Tuple *, int);
void __fastcall WvmLoReturn(tagFUNC *, Tuple *);
void __fastcall WvmLoCompare(tagFUNC *, Tuple *);
void __fastcall WvmLoExcept(tagFUNC *, Tuple *);
void __fastcall WvmLoMBUnary(tagFUNC *, Tuple *);
void __fastcall WvmLoOvCheck(tagFUNC *, Tuple *);
void __fastcall WvmLoQuestion(tagFUNC *, Tuple *);
void __fastcall WvmLoPopState(tagFUNC *, Tuple *);
void __fastcall WvmLoAddr(tagFUNC *, Tuple *);
void __fastcall WvmLoOperandAddr(tagFUNC *, Tuple *);
void __fastcall WvmLoIntConst(Tuple *);
void __fastcall WvmLoLoadSym(Tuple *);
Tuple *__fastcall WvmMakeInstr(unsigned, TupleType);
Tuple *__fastcall WvmMakeUnary(unsigned, TupleType, Tuple *);
Tuple *__fastcall WvmMakeBranch(unsigned, TupleType, unsigned char, Tuple *);
Tuple *__fastcall WvmMakeCall(unsigned, TupleType, Tuple *, unsigned char, tagCALLDESCR *);
Tuple *__fastcall WvmMakeIndirLoadStore(TupleType, unsigned char, int, int);
void __fastcall WvmMakeUnaligned(TupleType, int);
unsigned __fastcall WvmMapCondcodeToOpcode(Tuple *, TupleType);
char __fastcall WvmSymRequiresIndir(tagSYM *);
void __fastcall WvmLoSymbolAddr(Tuple *);
int __fastcall WvmSigIsET(tagCORSIG *, CorElementType);
tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *);
tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *);
void __fastcall WvmPromoteStructTemp(Tuple *, tagCORSIG *);
void __fastcall WvmEmitVerifiableByrefError(const unsigned short *, int);
STATETYPE __fastcall WvmCheckGeneratingInstruction(Tuple *, int);
STATETYPE __fastcall WvmProcessFindDef(Tuple *, int);
char *__fastcall __NMSG_TEXT(int);

// sym.obj
tagSYM *__fastcall SymMakeTmpReg(TupleType);
void __fastcall SymFree(tagSYM *);
void __fastcall SymPromoteTmpvar(tagSYM *, int);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
tagSYMBOL *__fastcall newsym(tagSSR_TYPE, tagMEMPOOL);

// p2symtab.obj / p2symtab-accessors.obj
tagSYMBOL *__cdecl GetCorMethodSym(const unsigned short *, const unsigned short *, char, char *, tagCORSIG *, int, ...);
void __fastcall SSSetBESym(tagSYMBOL *, tagSYM *);

// imeta / oograph
unsigned __fastcall IMetaSkipSigModifier(const unsigned char *, unsigned);
unsigned __fastcall IMetaGetFieldTypeDefToken(tagCILMETASCOPE *, unsigned);
tagOONODE *__fastcall ooFindType(tagOOHASH *, unsigned);

// misc helpers
void __fastcall assert(const char *, int);
unsigned __fastcall LinVirtualToPhysicalLine(unsigned, unsigned);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned);
int __fastcall to_be_emitted(tagSYMBOL *);
Tuple *__fastcall Copy(Tuple *);
extern "C" int __cdecl _FMcompare(const void *, ...);
extern "C" unsigned __int64 __cdecl _allshl(unsigned __int64, unsigned char);

// tuple.obj helpers not yet in the shared header
extern "C" Tuple *__fastcall InsertSrc1(Tuple *, Tuple *, Tuple *);
extern "C" Tuple *__fastcall ChangeToCall(Tuple *, unsigned, Tuple *, unsigned char);
extern "C" Tuple *__fastcall MakeCodeAddr(unsigned, Tuple *, void *, int, ...);
extern "C" int __fastcall GetIndex();
extern "C" unsigned char __fastcall EquivType(const void *, const void *);
extern "C" Tuple *__fastcall MakeIntConst(int, __int64, Tuple *, int);
extern "C" Tuple *__fastcall MakeUnary(unsigned, TupleType, Tuple *, int);
extern "C" Tuple *__fastcall MakeMbUnary(unsigned, TupleType, Tuple *, int);
extern "C" Tuple *__fastcall MakeTmpVar(int);
extern "C" Tuple *__fastcall MakeInstr(unsigned, TupleType, void *, void *);
extern "C" void __fastcall Remove(Tuple *);
extern "C" unsigned char __fastcall IsStatementRoot(tagFUNC *, Tuple *);
extern "C" void __fastcall WvmLoStoreSym(Tuple *, Tuple *);
extern "C" Tuple *__fastcall ChangeToExtract(Tuple *);
extern "C" Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);

extern void *g_103fa0c8, *g_103fa10c, *g_103fa114, *g_103fa118, *g_103fa11c;
extern void *g_103fa120, *g_103fa124, *g_103fa128, *g_103fa134;
extern void *g_103f99c4, *g_1003ac88, *g_1003adf8, *g_1003ae34;
extern int tls_index;
