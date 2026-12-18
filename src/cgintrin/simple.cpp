// Simple intrinsic expansions that build one instruction and return it.
#include "fleet/decls_s032.h"

// @ 0x1024c3b0 open schedule: the compiler schedules `xor edx,edx` after the epilogue instead of before MscMoveFMA3Src3
void CgiMMIntrinFMA3Reorder(Tuple *instr)
{
    Tuple *dst = instr->src;
    Tuple *mid = dst->next;
    Tuple *leaf = mid->next;
    if (((1 << leaf->kind) & 0x60) != 0)
        return;
    if (((1 << dst->kind) & 0x60) != 0 && ((1 << mid->kind) & 0x60) != 0)
        return;
    int zero = 0;
    SwapSrcs(instr);
    MscMoveFMA3Src3(instr, zero);
}

// @ 0x10248d80 open regalloc: the original keeps the argument array and the tuple in different registers around CgiIncAddGS
Tuple *CgiAddGS(Tuple *instr, Tuple **args)
{
    Tuple *t = args[1];
    if (t->kind == 7 && t->field_28 == 1) {
        if (t->field_2c != 0) {
            CgiIncAddGS(instr, args[0], t, *(TupleType *)&g_103fa5ec);
        }
    }
    return instr->next;
}

// @ 0x1024a2e0 open regalloc: the original loads the global into eax before the argument pushes; the build pushes the global directly
Tuple *CgiExpandXend(Tuple *instr, Tuple **args)
{
    TupleType ty = *(TupleType *)&g_103fa5ec;
    Tuple *t = MakeInstr(0x4f3, InsertBefore, instr, ty);
    if (tls_dcfc == 0 && FWvmSafe == 0) {
        AppendSrc(t, MakeSymSet(1));
        AppendDst(t, MakeSymSet(1));
    }
    return t;
}

// @ 0x1024a170 open regalloc: the original loads the global into eax before the argument pushes; the build pushes the global directly
Tuple *CgiExpandXabort(Tuple *instr, Tuple **args)
{
    Tuple *t = MakeUnaryNoDst(0x4f2, *(TupleType *)&g_103fa5ec, args[0]->next, InsertBefore, instr);
    if (tls_dcfc == 0 && FWvmSafe == 0) {
        AppendSrc(t, MakeSymSet(1));
        AppendDst(t, MakeSymSet(1));
    }
    return t;
}
