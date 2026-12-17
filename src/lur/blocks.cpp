// Block and loop walking in the loop unroller (lur.obj).
// build: ltcg /Ob0
#include "tuple.h"

// @ 0x101d20f0 layout
tagBLOCK *__fastcall LurDeriveBlock(Tuple *t)
{
    return t->kind != KIND_BLOCK ? LurDeriveBlock(t->prev) : (tagBLOCK *)t->field_28;
}
