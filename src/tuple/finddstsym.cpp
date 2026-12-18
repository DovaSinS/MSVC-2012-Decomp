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
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

// The first result that shares storage with a symbol.
// @ 0x10069360 forced 0,7,1,2,6,3,8,4,5
Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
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
