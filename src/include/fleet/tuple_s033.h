// tuple.h as fleet session s033 wrote it; its files build with this one (to be merged into tuple.h)
// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
struct tagMEMPOOL;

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

