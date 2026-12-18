// Replacing a register operand by an immediate in the global-register pass.

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                               // 0x0
    Tuple *next;                                // 0x4
    int opcode;                                 // 0x8
    unsigned char kind;                         // 0xc
    char pad_d[3];
    TupleType type;                             // 0x10
    char pad_14[0x14];
    __int64 value;                              // 0x28: the constant of an integer constant operand

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
};

struct tagSYM {
    char pad_0[0x2c];
    Tuple *operand;                             // 0x2c
};

enum { KIND_INT_CONST = 7 };

// @ 0x1019c650 forced 0,1,3,2
Tuple *__fastcall GrgChangeRegToImmed(Tuple *instr, Tuple *old, tagSYM *sym)
{
    Tuple *op = sym->operand;
    Tuple *repl;
    if (op->kind == KIND_INT_CONST)
        repl = Tuple::MakeIntConst(old->type, op->value);
    else
        repl = Tuple::Copy(op, MEMPOOL_DEFAULT);
    return Tuple::ReplaceSrc(instr, old, repl);
}
