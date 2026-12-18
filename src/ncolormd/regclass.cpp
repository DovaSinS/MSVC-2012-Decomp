// Machine-dependent questions about the register class a value belongs to.
#include "tuple.h"

// @ 0x101ab430 forced 0,1,2,4,3
int NColMdCanEnregType(TupleType type)
{
    unsigned short kind = (unsigned short)type.bits & 0xfff;
    if (kind > 4 || kind == 3)
        return 0;
    return (type.bits & 0x1f000) != 0x5000;
}
