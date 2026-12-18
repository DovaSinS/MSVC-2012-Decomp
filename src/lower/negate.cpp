// Lowering: negation of a tuple.
#include "tuple.h"

extern unsigned long __fastcall MapOpcode(unsigned long op);
extern Tuple *__fastcall MscSSEFloatNeg(Tuple *t);

// @ 0x1014e9e0 exact
Tuple *__fastcall LoNegate(Tuple *t)
{
    if (!((1u << t->type.BaseType()) & 0x1e))
        return MscSSEFloatNeg(t);
    t->opcode = MapOpcode(0x169);
    return t;
}
