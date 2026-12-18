// Block and loop walking in the loop unroller (lur.obj).
// build: ltcg /Ob0
#include "tuple.h"

// @ 0x101d20f0 forced 0,2,1,3
tagBLOCK *__fastcall LurDeriveBlock(Tuple *t)
{
    while (t->kind != KIND_BLOCK)
        t = t->prev;
    return (tagBLOCK *)t->field_28;
}
