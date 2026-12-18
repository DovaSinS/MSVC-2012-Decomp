// Making an integer constant of a given type (lur.obj).
#include "lur.h"

// @ 0x101aef50 forced 0,1,3,2
Tuple *__fastcall LurMakeConstWithType(Tuple *t, TupleType type)
{
    if (t->type.IsCompatibleWith(type))
        return t;
    return Tuple::MakeIntConst(type, *(__int64 *)&t->field_28);
}
