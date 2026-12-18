// Whether a use's side effects cover those of an expression.
class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;                             // 0x0c
    char pad_d[0x17];                               // 0x0d..0x23
    void *sym;                                      // 0x24
    char pad_28[8];                                 // 0x28..0x2f
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *FindUse(Tuple *, Tuple **);
};

struct tagSYM { char pad_0[0x18]; void *field_18; };
unsigned char __fastcall GoptCoveredBySideEffect(Tuple *t, Tuple *u);

// @ 0x1019b170 open schedule: the build stores t to a stack home before the first QuerySideEffectHelper call; the original does not
unsigned char __fastcall GoptCoveredBySideEffect(Tuple *t, Tuple *u)
{
    unsigned char result = Tuple::QuerySideEffectHelper(u, 1);
    unsigned char kind = t->kind;
    if (kind == 0xe) {
        Tuple *s = t->src;
        void *saved = *(void **)((char *)s + 4);
        *(void **)((char *)s + 4) = 0;
        result |= Tuple::QuerySideEffectHelper(t, 1);
        *(void **)((char *)s + 4) = saved;
    } else if (kind == 0x12) {
        result |= Tuple::QuerySideEffectHelper(t, 1);
    } else {
        Tuple *s = t->src;
        t->src = 0;
        result |= Tuple::QuerySideEffectHelper(t, 1);
        t->src = s;
    }
    Tuple *d = t->dst;
    if (d && (((1u << d->kind) & 6) != 0)) {
        tagSYM *sym = (tagSYM *)d->sym;
        if (sym->field_18) {
            Tuple *use;
            Tuple *found = Tuple::FindUse(t, &use);
            if (found)
                result |= GoptCoveredBySideEffect(found, use);
        }
    }
    return result;
}
