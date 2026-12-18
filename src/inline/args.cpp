// Type matching of actual and formal arguments.
#include "fleet/tuple_s012.h"

// @ 0x10094e80 open schedule: the frame, shifts and bit tests match; the original interleaves the two BaseType computations and keeps the low-bit compare out of line with a different mask idiom
int __fastcall InlArgumentsTypeMatch(Tuple *t1, Tuple *t2)
{
    Tuple *save = t1;
    unsigned k1 = t1->type.BaseType();
    unsigned k2 = t2->type.BaseType();
    if ((k2 == 5) != (k1 == 5))
        return 0;
    if (k2 == 5 && k1 == 5)
        return 1;
    if (!((1u << k1) & 0x1e) || !((1u << k2) & 0x1e)) {
        unsigned short u2 = (unsigned short)t2->type.bits;
        unsigned short u1 = (unsigned short)save->type.bits;
        return (u2 & 0xfff) >= (u1 & 0xfff);
    }
    return 1;
}
