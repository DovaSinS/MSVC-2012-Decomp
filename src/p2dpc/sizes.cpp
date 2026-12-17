// HLSL size queries from p2dpc.obj.
#include "p2dpc.h"

struct tagSYM { char field_0[0x24]; int field_24; };

class Tuple {
public:
    char field_0[0x10];
    unsigned short field_10;
};

// @ 0x10234360 exact
unsigned __fastcall DPCCodeEmitter::GetTupHLSLSize(Tuple *t)
{
    if (UseDwordType(t)) return 4;
    return t->field_10 & 0xfff;
}

// @ 0x10234330 open other: the original uses push 4/pop ecx/idiv for the /4; /O1 strength-reduces to shifts
unsigned __fastcall DPCCodeEmitter::GetSymHLSLArraySize(tagSYM *s)
{
    return (unsigned)((s->field_24 + 3) / 4);
}

// @ 0x10234340 open schedule: the original tail-calls GetSymHLSLArraySize; ours goes through a join block
unsigned __fastcall DPCCodeEmitter::GetSymHLSLSize(tagSYM *s)
{
    if (UseArray(s)) return GetSymHLSLArraySize(s);
    return 4;
}
