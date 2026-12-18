// Moving expressions between tuples during inlining.
#include "fleet/tuple_s012.h"

extern Tuple *__fastcall MoveExpr(Tuple *t, int n);

// @ 0x101a3290 open schedule: the original schedules push edi after the load of field_24 and keeps the result in ebx across the epilogue; the build hoists the push and returns eax through a shared epilogue
Tuple *__fastcall MoveExprTuple(Tuple *a, Tuple *b, int c)
{
    if ((1 << a->kind) & 6) {
        Tuple *x = *(Tuple **)((char *)a->field_24 + 0x18);
        if (x) {
            Tuple::Unlink(x);
            *(short *)((char *)x + 0x24) += (short)c;
            Tuple::InsertBefore(b, x);
            return MoveExpr(x, c);
        }
    }
    return b;
}
