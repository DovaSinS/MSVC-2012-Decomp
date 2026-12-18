// Replacing an unaligned access with a masked constant and a unary operation.
#include "tuple.h"

int __fastcall WvmIsUnaligned(TupleType type, int n);
Tuple * __fastcall WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src);
extern TupleType g_103fa118;
extern TupleType g_103fa10c;

// @ 0x10183110 open regalloc: the original reserves a stack slot for the TupleType argument of WvmIsUnaligned (push ecx) and keeps ECX live across the call
void __fastcall WvmMakeUnaligned(TupleType type, int n)
{
    if (!WvmIsUnaligned(type, n))
        return;
    Tuple *c = Tuple::MakeIntConst(g_103fa118, (int)type.bits);
    WvmMakeUnary(0x6ab, g_103fa10c, c);
}
