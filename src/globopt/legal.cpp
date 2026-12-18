// Legality of folding a single-use copy (globopt.obj).
struct tagSYM;

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    unsigned bits;                                  // 0x10, TupleType
    int field_14;
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    void *reg;                                      // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char rest[0x24];

    static Tuple *__fastcall FindSrcSym(Tuple *, tagSYM *);
    static void __fastcall RemoveSrc(Tuple *, Tuple *);
    static void __fastcall Free(Tuple *);
};

struct tagSYM {
    char field_0[0x30];
    Tuple *field_30;
};

Tuple *__fastcall GoptSummarizeExpression(Tuple *, unsigned char, unsigned char, unsigned char *);
Tuple *__fastcall GoptFindTreeTop(Tuple *);
int __fastcall ItfMovableInRange(Tuple *, Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyProp(Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropInto(Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropValue(tagSYM *, tagSYM *, Tuple *);
extern __declspec(thread) char tls_8[];

// @ 0x1009b880 open frame: the original reserves 0x10 bytes of locals and keeps the kind test, the equality flag and sum1 in named slots; ours reserves 0xc and keeps them in registers; its TLS read is add eax,8 / cmp [eax+0x123ec]
unsigned char __fastcall GoptSingleUseCopyPropLegal(Tuple *def, Tuple *use, tagSYM *sym)
{
    unsigned char out1 = 0;
    unsigned char out2 = 0;
    unsigned char result = 0;
    if (use->kind == 0x10)
        return 0;
    Tuple *sum1 = GoptSummarizeExpression(def, 0, def->field_2c == use->field_2c, &out1);
    if (!sum1)
        return 0;
    Tuple *sum2 = GoptSummarizeExpression(GoptFindTreeTop(use), 1, 1, &out2);
    if (!sum2) {
        Tuple::Free(sum1);
        return 0;
    }
    Tuple *src = Tuple::FindSrcSym(sum2, sym);
    Tuple::RemoveSrc(sum2, src);
    if (ItfMovableInRange(sum2, sum2, sum1)) {
        if (def->next == use || ItfMovableInRange(sum2, use->prev, sum1))
            result = 1;
    }
    Tuple::Free(sum2);
    Tuple::Free(sum1);
    if (*(int *)&tls_8[0x123ec]) {
        Tuple *ss = Tuple::FindSrcSym(use, sym);
        result = 0;
        if (GoptWvmCanCopyProp(use, def) &&
            GoptWvmCanCopyPropValue((tagSYM *)ss->sym, sym, def->src) &&
            GoptWvmCanCopyPropInto(use, def->src))
            result = 1;
    }
    return result;
}
