// The instruction list. Offsets are read off the code of 17.00.61030; say in the pull request which function shows a new one.
#pragma once

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;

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
    unsigned char field_38[4];
    void *field_3c;
    unsigned char field_40[8];
    unsigned short field_48;
    int field_38;
    void *field_3c;                                 // a larger vectoriser record (see src/include/vect.h)

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *__fastcall FindNextInstrBB(Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static tagBLOCK *__fastcall FindBlock(Tuple *t);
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
    static void Free(Tuple *t);
    void set_isGcPtrRef(unsigned char v);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
};
