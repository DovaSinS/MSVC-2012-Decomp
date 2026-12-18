// tuple.h as fleet session s045 wrote it; its files build with this one (to be merged into tuple.h)
// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
enum tagMEMPOOL { MP_HEAP = 0 };

// Tuple::kind
enum {
    KIND_REG = 1,          // a register operand
    KIND_PAS = 0x0b,       // the set of memory locations a call or store may touch
    KIND_BLOCK = 0x19,     // start of a basic block
    KIND_LABEL = 0x1a,
};

// Tuple::flags
enum { TUPLE_IS_INSTR = 1 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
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
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
    static Tuple *AppendDst(Tuple *t, Tuple *sym);
    static void AppendTmpregDst(Tuple *t, Tuple *sym);
    static void Free(Tuple *t);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *CopyList(Tuple *first);
    static void RemoveCaseList(Tuple *t);
    static Tuple *FindNextUseBB(Tuple *t, tagSYM *sym);
    static int CmpInstrs(Tuple *a, Tuple *b);
    static int CmpInstrsRename(Tuple *a, Tuple *b);
    static unsigned char IsOpcodeBinary(unsigned long opcode);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindNextLabelOrInstrBB(Tuple *t);
    static Tuple *FindRegUseBB(Tuple *t, tagSYM *sym, Tuple **out);
private:
    static void * __fastcall operator new(unsigned n, tagMEMPOOL pool);
public:
    static Tuple *MakeTextConst(char *text);
    static Tuple *MakePhysRegTmpVar(unsigned long reg, TupleType type);
    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static int CallHasIEEE(Tuple *t);
    static Tuple *MakeSplit(tagBV *bv);
    static unsigned char IsOpcodeUnary(unsigned long opcode);
    static Tuple *ExtractLeaf(Tuple *t, TupleType type, unsigned imm, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void ReplaceJumpTableTarget(Tuple *t, Tuple *a, Tuple *b);
    static unsigned char QuerySideEffectForDeadStore(Tuple *t);
    static Tuple *ReplaceRefInstrLeaf(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *FindProperDefSymBBLimited(Tuple *t, tagSYM *sym, Tuple **out, int limit);
    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *MakeIndir(unsigned long reg, TupleType type, tagSYM *sym, long imm, Tuple *a, Tuple *b, unsigned char flags);
    static void RemoveFromBranchList(Tuple *t, Tuple *b);
    static Tuple *MakeLabelRef(Tuple *t, short label);
    static void AddToBranchList(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *HoistLeaf(Tuple *t, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *arg);
    static void ChangeToExtract(Tuple *t);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char flags);
    static int QueryCallSideEffect(Tuple *t);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static void ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
};

tagSYM * __fastcall SymMakeTmpVar(TupleType type);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall ItfPartialInterfSymLeaf(tagSYM *sym, Tuple *t);
