// Miscellaneous bgi.obj helpers.
#include "fleet/bgi_s028.h"

// @ 0x101c6c30 forced 0,2,1,3
Tuple *FirstInstruction(tagFUNC *func)
{
    Tuple *t = func->field_8->blocks->first;
    while (!(t->flags & TUPLE_IS_INSTR))
        t = t->next;
    return t;
}

// @ 0x101c6dd0 exact
int HasEmptyBody(tagFUNC *func)
{
    for (Tuple *t = func->field_8->blocks->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return 0;
    }
    return 1;
}

// @ 0x101c8700 exact
int IsBlockBoundary(Tuple *t)
{
    return t->kind == 0x19 || t->kind == 0x11 || t->kind == 0x1a || t->kind == 0xf;
}

// @ 0x101c8a60 open other: ECX survives SSGetBESym call; needs interprocedural register knowledge
unsigned NumZeroBits(tagSYMBOL *a, tagSYMBOL *b)
{
    tagSYM *sym = SSGetBESym(a);
    unsigned c = (a->field_18 + 7 + sym->field_24) & ~7u;
    return (b->field_18 - c) >> 3;
}

