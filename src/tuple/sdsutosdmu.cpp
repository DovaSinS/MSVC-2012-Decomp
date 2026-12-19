struct tagSYM;
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;
    char field_28[0xc];
    Tuple *dst;
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *ChangeToSym(Tuple *t);
    static void ChangeSDSUtoSDMU(Tuple *t);
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;
    tagSYM *overlaps;
    int field_14;
    Tuple *def;
};
void SymSetSyDef(tagSYM *sym, Tuple *def);

// Turns the result of an instruction and its only use into a symbol that can have more uses.
// @ 0x1016c6a0 exact
void Tuple::ChangeSDSUtoSDMU(Tuple *t)
{
    Tuple *use;
    Tuple *dst = t->dst;
    FindUse(t, &use);
    if (dst->kind != 2)
        ChangeToSym(dst);
    if (use->kind != 2)
        ChangeToSym(use);
    tagSYM *sym = dst->sym;
    if (!sym->base->overlaps)
        sym->def = 0;
    else
        SymSetSyDef(sym, 0);
}
