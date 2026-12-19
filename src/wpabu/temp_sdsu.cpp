#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;
    char field_1c[0x1c];
    Tuple *field_38, *field_3c;
    int field_40;
    unsigned char flags;
};

// @ 0x1019ff30 forced 0,3,10,11,1/9,2,4,5,6,7,8
int WpaBUIsTempSDSU(Tuple *t)
{
    if (((1u << t->kind) & 6) && t->sym->definition)
        return 1;
    if (!((1u << t->kind) & 6) || t->sym->kind != 3)
        return 0;
    tagSYM *sym = t->sym;
    return !(sym->flags & 2) && sym->field_3c && !(sym->flags & 1) && sym->field_38;
}
