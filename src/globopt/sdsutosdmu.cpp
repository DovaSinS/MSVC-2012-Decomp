struct tagSYM;
class Tuple {
public:
    int field_0;
    Tuple *next;
    char field_8[4];
    unsigned char kind;
    char field_d[0xf];
    struct Leaves *leaves;
    char field_20[4];
    tagSYM *sym;
    static Tuple *ChangeToSym(Tuple *t);
    static void ChangeSDSUtoSDMU(Tuple *t);
};
struct Leaves {
    char field_0[0xc];
    Tuple *first;
};
struct UseList {
    UseList *next;
    int field_4;
    Tuple *user;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    char field_1c[0x20];
    UseList *uses;
};

// Turns a temporary with one use into a symbol with many.
// @ 0x1016c660 forced 0,4,8,9,10,1,2,6,7,3,5,11
void GoptChangeSDSUtoSDMU(tagSYM *sym)
{
    for (UseList *u = sym->uses; u; u = u->next)
        if (u->user->leaves)
            for (Tuple *l = u->user->leaves->first; l; l = l->next)
                if (l->kind == 1 && l->sym == sym) {
                    Tuple::ChangeToSym(l);
                    break;
                }
    Tuple::ChangeSDSUtoSDMU(sym->def);
}
