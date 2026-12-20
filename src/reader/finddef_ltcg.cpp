// build: ltcg
// RdrFindDefSymFromTheInstr (reader.obj). The whole-program link knows that Tuple::FindDstSym leaves edx (the
// symbol) alone, so the walk passes sym in edx without saving it; the body below is the real FindDstSym
// (tuple/finddstsym.cpp, 0x10069360), which does the same.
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
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base == sym->base && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// @ 0x101e1db0 exact
Tuple *RdrFindDefSymFromTheInstr(Tuple *t, tagSYM *sym)
{
    while (t) {
        if ((t->flags & 1) && Tuple::FindDstSym(t, sym))
            return t;
        t = t->prev;
    }
    return 0;
}
