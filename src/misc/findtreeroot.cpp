struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    int type;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// Follows single uses up to the instruction that is the root of the expression.
// @ 0x10181840 exact
Tuple *FindTreeRoot(Tuple *t)
{
    Tuple *leaf;
    while (t) {
        Tuple *d = t->dst;
        if (!d || d->next || !((1 << d->kind) & 6) || !d->sym->def)
            break;
        Tuple *use = Tuple::FindUse(t, &leaf);
        if (!use)
            break;
        t = use;
    }
    return t;
}
