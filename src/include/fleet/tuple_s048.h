// tuple.h as fleet session s048 wrote it; its files build with this one (to be merged into tuple.h)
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

    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindLeafPrev(Tuple *list, Tuple *leaf);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextInstrSegment(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static void ClearLinenumbers(Tuple *first, Tuple *end);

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
};
