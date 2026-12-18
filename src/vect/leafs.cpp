// Leaf matching for vectorised memory references.
#include "vect.h"

bool __fastcall VECT_SameArrayBaseAndSubscripts(Subscript *a, Subscript *b);

struct LeafTuple {
    char pad[0xc];
    unsigned char kind;
};

// @ 0x101a9240 exact
bool __fastcall VECT_MatchLeafs(Tuple *a, Subscript *b, Tuple *c, Subscript *d)
{
    if (!Tuple::CmpLeafs(a, c))
        return true;
    if (((LeafTuple *)a)->kind == 6 && ((LeafTuple *)c)->kind == 6 &&
        b && d && VECT_SameArrayBaseAndSubscripts(b, d))
        return true;
    return false;
}
