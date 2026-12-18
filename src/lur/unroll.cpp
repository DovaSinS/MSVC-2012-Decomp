#include "ssa.h"

struct tagLUR { char data[0x10800]; };
struct tagFUNC { char data[0x100]; };

// Unroll a while-loop. The original calls a long chain of Lur* helpers to peel
// the body, rename IVs, tie duplicates and generate final values; the exact
// sequence is not reconstructed.
// @ 0x101d3b10 open other: the helper-call sequence for peeling/renaming is not reproduced
void __fastcall LurUnrollWhileLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func)
{
    (void)loop; (void)lur; (void)func;
}
