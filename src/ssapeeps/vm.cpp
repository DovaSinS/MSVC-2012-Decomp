#include "ssa.h"

// Peephole recognising a VM (vmread/vmwrite-style) chain. The original walks a
// chain of SSA definitions:
//   t's single use / def -> opcode 0x27a -> 0x278 -> 2 -> 0x13b,
// each step going through FindDstRegInterf and the single-use check on the SSA
// use list at tls_114cc.  It then reads the condition code with CCPTupCondcode,
// maps it (CC = 1 or 2 -> 8 or 9) with CCPChangeCC, replaces a source with
// PpSsaTupReplaceSrc, and splits the two intermediate definitions into
// exception tuples via MakeExcept / UnlinkDst / AppendDst / InsertAfter /
// Remove.  The exact helper sequence and register allocation are not reproduced.
// @ 0x102209b0 open other: the SSA definition-chain walk and the exception-tuple rewrite sequence are not reproduced
int __fastcall PpSsaVM(Tuple *t, Tuple **out)
{
    (void)t;
    (void)out;
    return 0;
}
