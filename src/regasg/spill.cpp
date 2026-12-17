// Spilling a value from a register into memory.
#include "regasg.h"

// @ 0x101e3e40 open other: a 598-byte function that rewrites a tuple sequence with MakeTmpVar, MakeReg,
// LoMoveOpcode, MakeUnary, MakeTmpUnary and SymMakeEquiv; too many interacting helper calls to reproduce
// byte-exactly here
void __fastcall RegSpill(unsigned long reg, Tuple *t, Tuple *block)
{
}
