#include "tuple.h"

// @ 0x100cce90 exact
bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}
