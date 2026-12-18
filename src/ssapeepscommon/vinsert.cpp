#include "ssa.h"

// Recognise a VINSERT128 pattern and rewrite it. The original walks definitions
// through PpSsaFindDef and a long opcode table, calling MapOpcode/Init/
// ChangeLeafType and the PpSsaTup* helpers; the exact sequence is not reproduced.
// @ 0x1021fda0 open other: the opcode-table walk and helper-call sequence are not reproduced
int __fastcall PpSsaVINSERT128(Tuple *t, Tuple **out)
{
    (void)t; (void)out;
    return 0;
}
