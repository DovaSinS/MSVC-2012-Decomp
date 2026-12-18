// MSIL unary operators and type conversions.
#include "msil.h"

void Tuple::InsertBefore(Tuple *, Tuple *) {}

// @ 0x10201240 exact
Tuple *__fastcall MSILUnaryOp(Tuple *t, unsigned long opcode, Tuple *where, int arg4, int arg5)
{
    int saved = *(int *)&t->prev;
    TupleType ty = t->type;
    Tuple *r = Tuple::MakeTmpUnary(opcode, ty, t, Tuple::InsertBefore, where);
    Tuple *dst = r->dst;
    if ((ty.bits & 0x1f000) == 0x5000) {
        Tuple *r2 = Tuple::MakeTmpUnary(0x517, ty, dst, Tuple::InsertBefore, where);
        dst = r2->dst;
    }
    Tuple *c = Tuple::Copy(dst, (tagMEMPOOL)0);
    *(int *)&c->prev = saved;
    return c;
}
