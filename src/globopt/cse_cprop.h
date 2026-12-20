// What common-subexpression elimination and single-use copy propagation read of tuples, symbols and blocks
// (GoptCommonSubExpression, GoptSingleUseCopyProp). Offsets are read off those two functions.
#pragma once

class Tuple;
struct tagBV;
struct tagFUNC;
struct tagBLOCK;
struct tagSYMBOL;
struct tagGOPTLIST;
struct tagSBVNEXTPOS;

enum FPMOperation { FPMOperationCse = 0xd };
enum tagMEMPOOL { Mempool_0 = 0 };

enum {
    OP_SYMREF = 0x4fc,
    OP_50D = 0x50d,
    OP_ASSIGN = 0x510,
    OP_STOREVALUE = 0x512,
    OP_CONVERT = 0x514,
    OP_FPROUND = 0x517,                              // put on a floating value that loses its assignment
    OP_BLOCKCOPY = 0x525,
    OP_CBRANCH = 0x53d,
    OP_CONDSET = 0x552,
};

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagHSHENTRY {
    void *field_0;
    int opcode;                                     // 0x04
    void *field_8;
    Tuple *target;                                  // 0x0c: where an OP_STOREVALUE entry was stored
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08: 3: a temporary, 5: a parameter
    char field_9[3];
    tagSYM *root;                                   // 0x0c: the first symbol of those sharing this storage
    tagSYM *nextEquiv;                              // 0x10: the next one
    char field_14[4];
    Tuple *definition;                              // 0x18: the only definition of a single-use temporary
    tagHSHENTRY *value;                             // 0x1c: the expression this symbol stands for
    unsigned long number;                           // 0x20: its bit in the symbol vectors
    int size;                                       // 0x24
    int offset;                                     // 0x28
    tagSYM *nextCandidate;                          // 0x2c: GoptSingleUseCopyProp's candidates
    char field_30[4];
    tagSYM *nextActive;                             // 0x34: those with a definition or use in hand
    short field_38;
    unsigned short field_3a : 3;                    // 0x3a
    unsigned short isCandidate : 1;
    unsigned short isLiveOutside : 1;
    unsigned short field_3a_5 : 11;
    char field_3c[0x14];
    tagGOPTLIST *folds;                             // 0x50: the copies to fold, as GoptSingleUseCpropUse found them
    char field_54[8];
    tagGOPTLIST *defs;                              // 0x5c: the definitions that reach this point
    tagGOPTLIST *uses;                              // 0x60: the uses seen since
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d: 1: an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;                                //   operands
        unsigned pas;
        struct {                                    //   instructions, in the global optimiser
            unsigned char pendingFolds;             //     copies still to be folded into this one
            unsigned char cseState;                 //     3: keep; 0xa, 0xb: see GoptSingleUseCopyProp
        };
    };
    union { unsigned index; tagSYMBOL *callee; };   // 0x28
    union { tagSYM *conditionSym; tagBLOCK *home; }; // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    unsigned char field_3c;

    static int CmpLeafs(Tuple *a, Tuple *b);
    static void Free(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static tagBLOCK *FindBlock(Tuple *t);
    static void SetInstrBlock(tagFUNC *func);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void Remove(Tuple *t, int how);
    static void SetKind(Tuple *t, unsigned char kind);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeMbUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Tuple *size,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

// The optimiser's pooled list node.
struct tagGOPTLIST {
    tagGOPTLIST *next;                              // 0x00
    union { Tuple *tuple; tagSYM *sym; };           // 0x04: the instruction
    union { Tuple *def; tagGOPTLIST *defs; };       // 0x08: in folds the copy, in defs the operand defined
    union { Tuple *use; tagGOPTLIST *uses; };       // 0x0c: in folds the instruction, in uses the operand
};

#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBVNODE *next;                               // 0x0c
};
#pragma pack(pop)
struct tagBV {
    tagSBVNODE *head;
};

extern const unsigned __int64 BIT_masks[];

// The operand kinds that name a symbol are 1 and 2, the bits 2 and 4 of the mask. Testing the mask in a local before
// returning it gives the original's `and eax, 6` where a plain return gives `test al, 6`.
static __forceinline int IsSymRef(Tuple *leaf)
{
    int isRef = (1 << leaf->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

// The masked bit is written out twice: kept in a local, the not-found path loses its `xor edx, edx`.
static __forceinline tagSBVNODE *SbvFindNode(tagBV *bv, unsigned long bit)
{
    for (tagSBVNODE *n = bv->head; n; n = n->next)
        if (n->firstBit >= (bit & ~63UL)) {
            if (n->firstBit != (bit & ~63UL))
                return 0;
            return n;
        }
    return 0;
}

// SbvTestBit's body, which these functions have in line.
static __forceinline int SbvTest(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = SbvFindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}
