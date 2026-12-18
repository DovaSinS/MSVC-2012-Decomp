#include "tuple.h"

// @ 0x10049660 exact
int __fastcall FgStartsExceptBlock(Tuple *t)
{
    return t->opcode == 0x56f || t->opcode == 0x56d || t->opcode == 0x573;
}
