// tuple.h as fleet session s063 wrote it; its files build with this one (to be merged into tuple.h)
// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagREGION;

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
    int field_38;
    int field_3c;

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);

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
};
