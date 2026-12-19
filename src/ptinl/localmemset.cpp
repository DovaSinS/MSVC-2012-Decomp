#include "tuple.h"
struct tagBV;
tagBV *SbvCreateFrom(tagBV *bv);

// Gives a call its own copy of the local memory set, unless it has one.
// @ 0x1017d0b0 exact
void PtInlSetLocalMemSet(Tuple *t, tagBV *set)
{
    if (!t->field_2c)
        t->field_2c = (int)SbvCreateFrom(set);
}
