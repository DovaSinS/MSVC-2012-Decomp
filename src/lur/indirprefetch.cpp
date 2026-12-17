#include "ssa.h"

// Insert an indirect prefetch for a loop's induction variable.
// The original builds a chain of SSA temporaries around LurInsertPrefetch; the
// helper calls and the exact temporary/opcode sequence are not reconstructed.
// @ 0x101d28c0 open other: the SSA-construction sequence (SymSetSyDef, MakeTmpVar,
// SymPromoteTmpvar, MakeIntConst, MakeUnary, MakeTmpBinary and the ssa_DefNo
// assignments) is not reproduced
Tuple *__fastcall LurInsertIndirPrefetch(tagLOOP *loop, Tuple *t, int a, int b)
{
    (void)loop; (void)t; (void)a; (void)b;
    return 0;
}
