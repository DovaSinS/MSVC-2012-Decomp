// Address-instruction recognition in the vectoriser.
// build: ltcg
#include "vect.h"

// @ 0x10162070 forced 0,2,4,5,1,3~
bool __fastcall VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

// @ 0x10162050 forced 0,2,3,1
bool __fastcall VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}
