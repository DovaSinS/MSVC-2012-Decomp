#include "tuple.h"

// @ 0x101ab710 exact
Tuple *__fastcall LurNegate(Tuple *t)
{
    __int64 value = -*(__int64 *)((char *)t + 0x28);
    return Tuple::MakeIntConst(*(TupleType *)((char *)t + 0x10), value);
}
