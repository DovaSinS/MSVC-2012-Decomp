#include "decls.h"

// @ 0x10172840 forced frame align pad
Tuple *__fastcall LurGenUpperCheck(Tuple **out, Tuple *t, __int64 val, int n)
{
    Tuple *r = Tuple::MakeTmpBinary(0x52d, t->type,
                                    Tuple::Copy(t, MEMPOOL_DEFAULT),
                                    Tuple::MakeIntConst(t->type, (n - 1) * val),
                                    Tuple::InsertAfter, *out);
    *out = r;
    return r->dst;
}
