// Shared declarations for the lur.obj reconstruction in this change set.
// Offsets are taken from the code of 17.00.61030.  Nothing here changes an
// existing header; every file that needs a declaration can include this one.
#pragma once
#include "lur.h"
#include "tuple.h"

struct tagSYM;
struct tagSYMBOL;

// The compiler's thread block.  lur.obj keeps its state in one block whose
// base is fetched once with fs:[0x2c]/__tls_index and then addressed by offset.
struct LurTls {
    char pad0[0xefa8];
    int field_efa8;              // 0xefa8
    char pad1[0xf5a4 - 0xefa8 - 4];
    unsigned char field_f5a4;    // 0xf5a4
    char pad2[0x10734 - 0xf5a4 - 1];
    int field_10734;             // 0x10734
    char pad3[0x1073c - 0x10734 - 4];
    int field_1073c;             // 0x1073c
    char pad4[0x114dc - 0x1073c - 4];
    int field_114dc;             // 0x114dc
};
extern __declspec(thread) LurTls tls_0;

extern int NoCodeGenPass;
extern "C" TupleType g_103e7fc0, g_103e7fcc, g_103e7fd0;
extern "C" int g_103e7fc4;
extern "C" const unsigned char RegAttrib[];

// Helper entry points.  Signatures follow the public names / calling convention.
int __fastcall LurCountTuples(tagLOOP *, int *, int *, int *, int *, int *, int *,
                              int *, int *, int *, int *, int *, int *);
int  __fastcall LurMultipleExits(tagLOOP *);
Tuple *__fastcall LurDeriveExitLabel(tagLOOP *);
void __fastcall LurRemoveIvStride(tagLOOP *);
void __fastcall RemoveBranch(Tuple *);
void __fastcall Remove(Tuple *);
Tuple *__fastcall CopyUniqueList(Tuple *, int);
void __fastcall LurTieDupToOriginal(Tuple *, Tuple *);
void __fastcall LurRenameIvs(tagLOOP *, int);
void __fastcall LurModifyInterf(tagLOOP *, Tuple *, int);
void __fastcall LurRemoveExtraPrefetches(tagLOOP *, int, int);
Tuple *__fastcall LurDeriveBottomOfCopy(Tuple *);
void __fastcall LurCalculateFinalValues(tagLOOP *, int, unsigned char);
void __fastcall PogoLurUnrollFixed(tagLOOP *, int, Tuple *);
int  __fastcall LurCompletelyUnroll(tagLOOP *, __int64, __int64);
int  __fastcall LurAdmissibleTuple(Tuple *, int);
int  __fastcall LurCheapDivision(Tuple *, Tuple *);
int  __fastcall LurIsDoubleIndirLoad(Tuple *, int);
int  __fastcall LurIsInstrInLoop(tagLOOP *, Tuple *);
int  __fastcall LurIsIvInstr(Tuple *, int);
int  __fastcall LurIsIvSrc(tagLOOP *, Tuple *, Tuple *, Tuple **, int *, int);
Tuple *__fastcall LurStrengthReductionNewInstr(Tuple *, TupleType, int);
void __fastcall LurStrengthReduceAppendSrc(Tuple *, Tuple *, TupleType, Tuple **, int *, tagBLOCK *, int);
void __fastcall LurInsertTree(Tuple *);
Tuple *__fastcall LurAddToIvHash(Tuple *, Tuple *, TupleType, int, int);
Tuple *__fastcall LurFindInIvHash(Tuple *, tagBLOCK *, int, int);
Tuple *__fastcall LurStrengthReduceInitialValue(tagLOOP *, Tuple *, Tuple *, TupleType, int);
Tuple *__fastcall LurFindIvWidenInsertionPoint(tagBLOCK *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned short __fastcall LurGetRotateOpcode(int);
struct tagSEC;
int  __fastcall LurCanRenameSecondaryIV(tagSEC *);
void __fastcall LurHoistAddr(tagLOOP *, Tuple *, int);
int  __fastcall LurInvariantTree(tagLOOP *, int);
Tuple *__fastcall LurHoistOpconvertForOpcmp(tagLOOP *, Tuple *, Tuple *);
void __fastcall LurTryWidenComparison(tagLOOP *, Tuple *);
void __fastcall LurSetIvHashVisited(tagLOOP *, int);
void __fastcall LurClearVisited(tagLOOP *);
void __fastcall ChangeSDSUtoSDMU(Tuple *, Tuple *);
Tuple *__fastcall LurDemandDrivenConstProp(Tuple *, __int64 *, int *);
Tuple *__fastcall LurInsertPrefetch(Tuple *, Tuple *, unsigned);
Tuple *__fastcall LurGenBinary(unsigned long opcode, Tuple *a, Tuple *b, Tuple *c);
int __fastcall LurNeedDuplicateZeroTripTest(tagLOOP *, unsigned char, unsigned char,
                                            unsigned char, unsigned char, unsigned char);
int  __fastcall allrem(int, int, int, int);
__int64 __fastcall allmul(int, int, int, int);
void __fastcall assert(char *, int);
void *__fastcall getmem(unsigned);
tagSYMBOL *__fastcall newlabel();
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned, __int64);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
Tuple *__fastcall SymPromoteTmpvar(Tuple *, int);
TupleType __fastcall Init(int *out, unsigned bits, unsigned width);
