// Lowering: adding a copy instruction.
#include "tuple.h"

extern unsigned long __fastcall LoMOVorLEA(Tuple *t);

// @ 0x101429c0 exact
void __fastcall LoMdAddCopy(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple::MakeUnary(LoMOVorLEA(b), a->type, a, b, Tuple::InsertAfter, c);
}
