// Whether copy propagation can rewrite an expression that has a single use.
struct tagSYM {
    char field_0[0x18];
    void *field_18;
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
    char pad_10[0x14];
    union { unsigned char field_24; tagSYM *sym; };
    char pad_28[8];
    Tuple *src;                                         // 0x30
};

// @ 0x10196680 open  other: the compiler here merges the second mask test and CSEs the s->sym load; the original keeps both
unsigned char GoptSingleUseCopyPropOptimizeExprOk(Tuple *t, tagSYM *sym)
{
    if (t->field_24 != 0)
        return 0;
    for (Tuple *s = t->src; s; s = s->next) {
        int mask = (1 << s->kind) & 6;
        if (mask != 0) {
            tagSYM *s2 = s->sym;
            if (s2->field_18) {
                if (!GoptSingleUseCopyPropOptimizeExprOk((Tuple *)s2->field_18, sym))
                    return 0;
                continue;
            }
            if (s2 != sym)
                return 0;
        }
    }
    return 1;
}
