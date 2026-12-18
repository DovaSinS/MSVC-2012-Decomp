// Look for a value that a single-use copy can take (globopt.obj).
struct tagSYM;
struct tagFUNC;
struct tagBV;
struct BitVec;
struct tagCopyRef;
class TupleType { public: unsigned bits; };

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                  // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;
        struct { unsigned char field_24; unsigned char cseState;
                 unsigned char field_26; unsigned char field_27; };
    };
    void *reg;                                      // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char rest[0x24];
};

struct tagSYM {
    char field_0[0xc];
    tagCopyRef *refs;                               // 0x0c
    char field_10[0x18];
    int start;                                      // 0x24
    int end;                                        // 0x28
};

struct tagCopyRef {
    char field_0[0x10];
    tagCopyRef *next;                               // 0x10
    char field_14[0x14];
    int start;                                      // 0x24
    int end;                                        // 0x28
    char field_2c[0x18];
    tagBV *bitvec;                                  // 0x44
};

struct tagBV {
    char field_0[4];
    BitVec *bits;                                   // 0x04
};

struct BitVec {
    char field_0[4];
    unsigned word_4;
    unsigned word_8;
    char field_c[0xc];
    int field_18;
    int index_20;
};

unsigned char __fastcall QuerySideEffectHelper(Tuple *, unsigned char);
unsigned char __fastcall GoptWvmCanCopyProp(Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropValue(tagSYM *, tagSYM *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropInto(Tuple *, Tuple *);
Tuple *__fastcall GoptFindCopyInitValue(tagFUNC *, tagSYM *, TupleType, int);
Tuple *__fastcall GoptCanCopyValue(Tuple *, Tuple *, tagSYM *, tagSYM *, Tuple *);
extern __declspec(thread) int tls_123f4;
extern int BIT_masks[];
extern int g_100013b4[];

// @ 0x1005b2e0 open other: the original scans the reference ranges and the bit vectors of a symbol, then calls GoptFindCopyInitValue/GoptCanCopyValue; the range/bit tests and their register allocation differ
Tuple *__fastcall GoptFindCopyValue(Tuple *a, Tuple *b)
{
    if (!(1u << b->kind & 6) || !b->sym || a->opcode == 0x577 ||
        QuerySideEffectHelper(b, 1) || (b->flags & 8))
        return 0;
    tagSYM *sym = b->sym;
    if (tls_123f4) {
        if (!GoptWvmCanCopyProp(a, b) ||
            !GoptWvmCanCopyPropValue((tagSYM *)a->src, sym, (Tuple *)sym->end) ||
            !GoptWvmCanCopyPropInto(a, (Tuple *)sym->end))
            return 0;
    }
    if (a->cseState == 0x12)
        return 0;
    for (tagCopyRef *r = sym->refs; r; r = r->next) {
        if (r->end > sym->end || r->start + r->end < sym->start + sym->end)
            continue;
        BitVec *bv = r->bitvec ? r->bitvec->bits : 0;
        if (!bv || bv->field_18)
            continue;
        unsigned idx = bv->index_20 & 0x3f;
        if ((BIT_masks[idx] & bv->word_4) | (g_100013b4[idx] & bv->word_8))
            continue;
        if (!bv->field_18)
            return GoptCanCopyValue(a, b, sym, sym,
                                    GoptFindCopyInitValue((tagFUNC *)0, sym, a->type, 1));
    }
    return 0;
}
