#include "decls.h"

// @ 0x10172840 open  frame: the closest body is byte-for-byte the same except that the original reserves one unused 4-byte local (push ecx / pop ecx); no source form was found that keeps that slot without adding stores
Tuple *__fastcall LurGenUpperCheck(Tuple **out, Tuple *t, __int64 val, int n)
{
    Tuple *r = Tuple::MakeTmpBinary(0x52d, t->type,
                                    Tuple::Copy(t, MEMPOOL_DEFAULT),
                                    Tuple::MakeIntConst(t->type, (n - 1) * val),
                                    Tuple::InsertAfter, *out);
    *out = r;
    return r->dst;
}
