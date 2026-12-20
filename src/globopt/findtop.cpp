// Walk from a tuple's destination symbol to the top of its expression tree.
struct tagSYM {
    char pad_0[0xc];
    unsigned char kind;                          // +0xc
    char pad_d[0xb];
    void *field_18;                              // +0x18
    char pad_1c[8];
    tagSYM *field_24;                            // +0x24
};

class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;                          // +0xc
    char pad_d[0x27];
    tagSYM *dst;                                 // +0x34
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};

// @ 0x1009bd00 open 93% other: the build narrows the kind mask to al and folds the field_24 test; the original keeps a full-width and and reloads field_24 for the call
Tuple *__fastcall GoptFindTreeTop(Tuple *t)
{
    tagSYM *sym = t->dst;
    if (sym && ((1u << sym->kind) & 6) && sym->field_24->field_18) {
        Tuple *use;
        Tuple *found = Tuple::FindUseSym(t, sym->field_24, &use);
        if (found)
            t = GoptFindTreeTop(found);
    }
    return t;
}
