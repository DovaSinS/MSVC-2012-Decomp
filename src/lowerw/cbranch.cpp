// Correcting the opcode of a conditional branch after lowering.
#include "tuple.h"

unsigned long __fastcall MapOpcode(unsigned long);
unsigned long __fastcall WvmMapCondcodeToOpcode(Tuple *, TupleType);

// @ 0x101f3220 exact
void __fastcall WvmLoCorrectCBranch(Tuple *t)
{
    unsigned long op = 0x628;
    if (t->opcode != 0x629 && t->opcode != op) {
        TupleType cond;
        cond.bits = (unsigned short)t->field_44;
        op = WvmMapCondcodeToOpcode(t, cond);
    } else {
        op += ((t->condition & 0x1f) != 1);
    }
    t->opcode = MapOpcode(op);
}
