// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagPROBEINFO;
struct tagLABELOFFSETLIST;
struct tagCILMETASCOPE;
struct tagCOMEHMARKER;
struct tagSYMLIST;
struct Tuple;
struct tagLABELOFFSETLIST {
    char field_0[4];
    tagLABELOFFSETLIST *next;
    char field_8[0x20];
    unsigned int field_28;
};
struct SymInfo {
    Tuple *sym;
    char field_4[6];
    unsigned char gcFlags;
    char field_b[0xd];
    Tuple *definer;             // +0x18
};
struct tagFUNC {
    char field_0[0x40];
    int field_40;
};
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
struct tagBV;
struct tagMEMPOOL;
struct tagBV;
enum tagMEMPOOL { MP_HEAP = 0 };
struct tagBV;
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagREGION;
struct tagTRYINFO {
    char pad[0xac];
    int field_ac;
};

// Tuple::kind
enum {
    KIND_REG = 1,          // a register operand
    KIND_PAS = 0x0b,       // the set of memory locations a call or store may touch
    KIND_BLOCK = 0x19,     // start of a basic block
    KIND_LABEL = 0x1a,
};

// Tuple::flags
enum { TUPLE_IS_INSTR = 1 };

enum TyBaseType { TY_UNKNOWN = 0, TY_U1 = 1, TY_I1 = 2, TY_U2 = 3, TY_I2 = 4, TY_U4 = 5, TY_I4 = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0, TY_ALIGN_1 = 1, TY_ALIGN_2 = 2, TY_ALIGN_4 = 4, TY_ALIGN_8 = 8 };

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    void __thiscall Init(TyBaseType, unsigned short, TyFEAlign);
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

extern TupleType *g_103f9834;                       // the empty-class type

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
    SymInfo *field_24;
    Tuple *field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    // 0x38..0x57: what the code of several objects reads there (globopt, vect, pogoopt). Where two pull requests
    // disagreed, the type here is the one every user compiles with.
    int field_38;
    int field_3c;                                   // a vectoriser record (vect.h), a label number (pogoopt), ...
    int field_40;
    int field_44;
    unsigned short field_48;                        // switched on by globopt/fold.cpp
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;
    int field_38;
    int field_3c;

    // More fields read by pogo.obj.
    struct tagPROBELABELINFO *labelInfo;            // 0x38
    int field_3c;
    int field_40;
    int field_44;
    unsigned short opcode16;                       // 0x48
    unsigned char flags_4a;                        // 0x4a

    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static void Remove(Tuple *t, int flag);
    static int GetParameterNumberFromSym(Tuple *t, tagSYM *sym);
    static unsigned __fastcall IsOpcodeBinary(unsigned op);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *info);
    char field_38[0x10];                // up to 0x48
    unsigned short field_48;

    static Tuple *Volatilize(Tuple *t, int flag);
    static Tuple *FindUse(Tuple *t, Tuple **uses);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindNextInstr(Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *extra);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    tagSYM *field_24;
    tagTRYINFO *field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    // Appended fields, used by the warning and SEH passes.
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short field_48;

    static Tuple *__fastcall FindPrev(Tuple *list, unsigned char kind);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *__fastcall InlineTupList(Tuple *t);
    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *FindNextInstrBB(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static tagBLOCK *FindBlock(Tuple *t);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeUnaryNoDst(unsigned long opcode, TupleType type, Tuple *t,
                                 void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *AppendSrc(Tuple *t, Tuple *a, Tuple *b);
    void set_isGcPtrRef(unsigned char v);
    static Tuple *InsertSrc1(Tuple *instr, Tuple *leaf);
    static int IsBeforeTup(Tuple *a, Tuple *b);
    static Tuple *FindAnAdjacentLabel(Tuple *t);
    static Tuple *FindPrevBB(Tuple *t, unsigned char kind);
    static Tuple *FindPrevPragmaEBB(Tuple *t);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *info);
    static unsigned char SkipPas(Tuple **p);

    // More of Tuple's own helpers, used by pogoopt.obj. Declarations only; no change to the layout above.
    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindNextOpcodeBB(Tuple *t, unsigned, unsigned);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindPrevInstr(Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    static int HasBranchLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int ListUsesReg(Tuple *t, struct tagSYM *);

    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void Unlink(Tuple *t);
    static Tuple *GetListTail(Tuple *t);
    static int HasBranchLabel(Tuple *t);
    static bool LeafListsAreEquivalent(Tuple *a, Tuple *b);

    // Helpers used by msil.obj, declared here so their calls keep the compiler's public names.
    typedef void (__fastcall *PFN)(Tuple *, Tuple *);
    static Tuple * __fastcall MakeTmpReg(TupleType);
    static Tuple * __fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeIntConst(TupleType, __int64);
    static Tuple * __fastcall MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                            unsigned short, PFN, Tuple *);
    static Tuple * __fastcall Copy(Tuple *, tagMEMPOOL);
    static Tuple * __fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, tagSYM *,
                                        unsigned int, unsigned char);
    static Tuple * __fastcall MakeSwitch(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, PFN, Tuple *);
    static Tuple * __fastcall MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
    static Tuple * __fastcall MakeLabel(tagSYMBOL *);
    static Tuple * __fastcall ChangeToExtract(Tuple *);
    static void __fastcall Free(Tuple *);
    int field_38;
    int field_3c;
    int field_40;
    void __cdecl set_isGcPtrRef(unsigned char);

    // More static lookups used by the profile-guided passes.
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstrBB(Tuple *);
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindNextLabelOrInstrBB(Tuple *);
    static Tuple *FindNextLabelOrInstr(Tuple *);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned long);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static tagBLOCK *FindBlock(Tuple *);
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static void Remove(Tuple *t, int flags);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *leaf,
                               void(__fastcall *insert)(Tuple *, Tuple *), Tuple *t);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static void InsertAfter(Tuple *where, Tuple *t);

    // Helpers in tuple.obj named by their public symbols.
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
    static Tuple *MakeCall(unsigned long op, TupleType type, Tuple *a, Tuple *b, unsigned char cc,
                           void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeInstr(unsigned long op, TupleType type,
                            void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *sym);
    static Tuple *MakeRegSet(tagBV *bv);
    void set_region(tagREGION *region);
    static void FreeList(Tuple *list);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static void Remove(Tuple *t, int n);
    void UnlinkSrc();
    void InsertAfterLeaf(Tuple *after, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *instr, Tuple *leaf);
    static Tuple *InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf);
    static void Free(Tuple *t);
    static Tuple *__fastcall MakeTmpVar(TupleType t);
};

// OpenMP symbol: the first word is the type used when making a temporary.
struct tagSYM {
    TupleType type;
};

tagSYMBOL * __fastcall funcnewlabel(tagFUNC *);
Tuple * __fastcall RdrAddCvts(Tuple **, TupleType, Tuple **);
tagSYM * __fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple * __fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned int);

// Thread-local state of the compiler, by offset in the thread's block.
extern __declspec(thread) TupleType tls_dca0;
extern __declspec(thread) TupleType tls_dc98;

    // Declaration helpers (used by the C++ intrinsics lowering code).
    static Tuple *__fastcall MakeUnary(const TupleType ty, Tuple *a, Tuple *b,
        void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
    static Tuple *__fastcall MakeUnaryNoDst(const TupleType ty, Tuple *a, Tuple *b,
        void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
    static Tuple *__fastcall MakeTmpUnary(const TupleType ty, Tuple *a,
        void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
    static Tuple *__fastcall MakeBinary(const TupleType ty, Tuple *a, Tuple *b,
        Tuple *c, void (__fastcall *cb)(Tuple*, Tuple*), Tuple *d);
    static Tuple *__fastcall MakeTernary(const TupleType ty, Tuple *a, Tuple *b,
        Tuple *c, void (__fastcall *cb)(Tuple*, Tuple*), Tuple *d);
    static Tuple *__fastcall MakeMultiSrc(const TupleType ty, Tuple *a, Tuple *b,
        Tuple *c, Tuple *d, void (__fastcall *cb)(Tuple*, Tuple*), Tuple *e);
    static Tuple *__fastcall MakeInstr(const TupleType ty,
        void (__fastcall *cb)(Tuple*, Tuple*), Tuple *c);
    static Tuple *__fastcall MakeIndir(const TupleType ty, tagSYM *sym, long a,
        Tuple *b, Tuple *c, unsigned d);
    static Tuple *__fastcall MakeReg(const TupleType ty, tagSYM *sym, Tuple *c);
    static Tuple *__fastcall MakeEa(const TupleType ty, tagSYM *sym, Tuple *c);
    static Tuple *__fastcall MakePhysReg(const TupleType ty);
    static Tuple *__fastcall MakeDataAddr(const tagSYM *sym);
    static Tuple *__fastcall MakeIntConst(TupleType ty, __int64 value);
    static Tuple *__fastcall MakeSymSet(unsigned n);
    static Tuple *__fastcall MakeExcept(const TupleType ty);
    static Tuple *__fastcall MakeTmpVar(TupleType ty);
    static Tuple *__fastcall MakeRegSet(tagBV *bv);
    static Tuple *__fastcall AppendSrc(Tuple *a, Tuple *b);
    static Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
    static Tuple *__fastcall ReplaceSrc(Tuple *a, Tuple *b, Tuple *c);
    static Tuple *__fastcall ReplaceDst(Tuple *a, Tuple *b, Tuple *c);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall Remove(Tuple *t, int n);
    static Tuple *__fastcall Volatilize(Tuple *t, int n);
    static void __fastcall UseLeaf(Tuple *t);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall Copy(Tuple *t);
};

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
