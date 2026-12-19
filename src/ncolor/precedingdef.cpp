// Whether a symbol is defined by an instruction earlier in the block. (preceding.cpp has the function open: its
// walk stops at the first tuple that is not an instruction, where the original walks on to the block's first
// tuple and answers 0 there; with this walk the build has the original's blocks and proves with its block order.)

enum { KIND_BLOCK = 0x19 };                          // Tuple::kind: start of a basic block
enum { TUPLE_IS_INSTR = 1 };                         // Tuple::flags

// What a symbol is read as: +0xc is the definition looked for.
struct tagSYM {
    char pad_0[0xc];
    tagSYM *field_c;
};

// What this reads of an operand (tuple.h has the whole class; FindDstSym is not declared there).
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    Tuple *prev;                                   // 0x18
    char pad_1c[8];
    union { int field_24; tagSYM *sym; };
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;

    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};

// Walking back from `t` to the block's first tuple: is `sym` defined by one of the instructions in between?
// @ 0x101a5640 forced 0,4,5,1,2,3,6,8,7
int NColSymHasPrecedingDefInSameBlock(tagSYM *sym, Tuple *t)
{
    tagSYM *defined = sym->field_c;
    for (t = t->prev; t->kind != KIND_BLOCK; t = t->prev) {
        if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, defined))
            return 1;
    }
    return 0;
}
