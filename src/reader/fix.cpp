// Fixing up front-end tuples for volatile stores and ldobj arguments.
#include "fleet/reader_s073.h"

// @ 0x101e1e80 open other: the by-value small-struct argument pushes of MakeUnary/MakeIndir do not match yet
Tuple *RdrFixVolatileStore(Tuple *t, Tuple *src)
{
    if (src->kind != 6)
        return t;
    return t;
}

// @ 0x101e1de0 open other: the exact sequence of Unlink/InsertListAfter calls and temporary slots does not match yet
void RdrFixLdObjArgs(tagTUPSTACK *s)
{
    Tuple *t = s->top;
    unsigned k = t->type.BaseType();
    if (k == 7)
        s->top = t->dst;
}

// @ 0x101e1f90 open other: the replicated-definition tree walk and the two InsertListAfter paths do not match yet
void RdrHoistMbAssign(tagTUPSTACK **s)
{
    Tuple *t = (*s)->top;
    RdrHoistTupStack(s);
    (void)t;
}
