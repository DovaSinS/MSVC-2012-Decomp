// Rewriting unfoldable comparisons.
#include "../globopt/globopt.h"

extern TupleType g_103e7904;
Tuple *MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                     void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
void LoptRewriteAddAsLEA(Tuple *t, tagSYM *sym);

struct tagGOPTLIST {
    Tuple *field_0;
    Tuple *field_4;
    unsigned char rest[0x18];
};

// @ 0x101c2e60 open other: the build orders the stack arguments of MakeIntConst and MakeHshBinary differently
void LoptRewriteUnfoldableCmp(Tuple *t, Tuple *a, tagGOPTLIST *list)
{
    Tuple *src = t->src;
    Tuple *c = Tuple::MakeIntConst(g_103e7904, 0);
    Tuple *r = MakeHshBinary(0x52c, src->type, src, c, Tuple::InsertBefore, t);
    ReplaceSrc(t, src, r->dst);
    list->field_4 = r;
    LoptRewriteAddAsLEA(r, (tagSYM *)a->field_24);
}
