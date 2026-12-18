#include "ssa.h"

// Hoist an add-immediate out of an address computation. The original examines
// several opcode forms and rewrites source tuples through MakeEa/ReplaceSrc/
// AppendSrc; the exact branch structure is not reproduced.
// @ 0x1021f1b0 open other: the opcode-form branches and MakeEa rewrite sequence are not reproduced
int __fastcall PpSsaHoistAddImmed(Tuple *t, Tuple **out)
{
    (void)t; (void)out;
    return 0;
}
