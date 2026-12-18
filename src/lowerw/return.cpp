// Return lowering in lowerw.obj. TupleType is passed by value through its copy constructor.
#include "tuple.h"

void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t);
void __fastcall WvmMakeReturn(unsigned long opcode, TupleType type);

// @ 0x101819a0 exact
void __fastcall WvmLoReturn(tagFUNC *func, Tuple *t)
{
    WvmLoOperand(func, t->src);
    WvmMakeReturn(0x621, t->type);
}
