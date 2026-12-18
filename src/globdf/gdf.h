// Local declarations for the globdf.obj functions.  These mirror the public
// names in data/functions.csv so the comparison resolves every call address.
#pragma once

struct tagBV;
struct tagSBV;
struct tagSBVNEXTPOS;
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagLOOP;
struct tagFUNC;
struct tagPAS;
struct tagMEMPOOL_placeholder;

enum tagMEMPOOL { GdfPool = 0 };

struct TupleType {
    unsigned bits;
};

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; Tuple *condSetterList; };
    int field_40;
    int field_44;
    unsigned char field_48[0x10];

    // Tuple's static helpers used by these functions.  Declared here so the
    // mangled names match the public names in data/functions.csv.
    static Tuple *__fastcall FindUse(Tuple *, Tuple **);
    static Tuple *__fastcall FindUseSym(Tuple *, tagSYM *, Tuple **);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static __int64 __fastcall FixIval(__int64, TupleType);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeHshBinary(unsigned long, TupleType, Tuple *, Tuple *,
                                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall UseLeaf(Tuple *);
    static void __fastcall AppendSrcInstrMemRefRegs(Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static Tuple *__fastcall FindNextInstr(Tuple *);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char);
    static Tuple *__fastcall FindPrevLabelOrInstr(Tuple *);
    static void *__fastcall operator new(unsigned, tagMEMPOOL);
};
#pragma pack(pop)

// bit vectors
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFreeNode(tagBV *);
void __fastcall SbvFree(tagBV *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
tagSBV *__fastcall SbvAlloc(tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void *__fastcall getmem(unsigned);

// symbols and tuples
void __fastcall GdfKillSym(tagSYM *);
int __fastcall GdfShouldIgnoreSymInAliveVarAnalysis(tagSYM *);
void __fastcall GdfGenAliases(unsigned);
int __fastcall WvmIsMBSpecialOverlap(tagSYM *, tagSYM *);
tagPAS *__fastcall ItfGetPas(unsigned);
tagSYM *__fastcall SymKeyToSym(unsigned long);
tagSYM *__fastcall HshEnterAssign(Tuple *, unsigned char);
tagSYM *__fastcall HshEnterAssertion(unsigned long, TupleType, Tuple *, Tuple *);
tagSYM *__fastcall HshEnterLocal(unsigned long, TupleType);
void __fastcall HshMakeSrcList(unsigned long, ...);
void __fastcall HshUpdateKillLists(tagSYM *);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char);
unsigned long __fastcall MapOpcode(unsigned long);

// glue
void __fastcall GdfCalcLiveDead(tagBLOCK *, tagBLOCK *);
void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *);
void __fastcall GdfKillSymList(tagSYM *);
tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *);
void __fastcall GoptCalcLoopLiveOut(tagLOOP *, tagBV *);
Tuple *__fastcall GoptFindTreeTop(Tuple *);
unsigned char __fastcall GoptCoveredBySideEffect(Tuple *, Tuple *);
unsigned long __fastcall GdfGetNaNSafeFloatAssertion(unsigned long, int);
