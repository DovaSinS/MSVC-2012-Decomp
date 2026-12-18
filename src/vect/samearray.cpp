// Same-array check for the vectoriser's subscripts.
#include "vect.h"

struct ArraySym {
    char pad[0xc];
    int field_c;
};

// @ 0x101a9290 forced 0,1,2,3,4,5,6,7,9,8
bool __fastcall VECT_SameArrayBaseAndSubscripts(Subscript *a, Subscript *b)
{
    Tuple *ta = (Tuple *)a->field_c;
    Tuple *tb = (Tuple *)b->field_c;
    if (a->coefficients != 0 || ta == 0 || b->coefficients != 0 || tb == 0)
        return false;
    if (((1 << ta->kind) & 0xc) != 0 &&
        ((1 << tb->kind) & 0xc) != 0 &&
        ((ArraySym *)ta->field_24)->field_c == ((ArraySym *)tb->field_24)->field_c)
        return true;
    return false;
}
