// Branch-target and fall-through tests on the final instruction (finlower.obj).
#include "tuple.h"

extern __declspec(thread) int tls_dd08;
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x100b56f0 open schedule: the original back-edge returns to the call at the entry; this build rotates the loop and tests at the top.
int __fastcall LoFinalIsBranchTarget(Tuple *t)
{
    Tuple *p;
    do {
        p = Tuple::FindPrevLabelOrInstr(t);
        if (!p)
            return 0;
        if (p->kind != KIND_LABEL)
            return 0;
        t = p;
    } while (!p->src);
    return 1;
}

int __fastcall LoFinalIsBranchFallThru(Tuple *t);

// @ 0x100b5710 open schedule: the profile keeps a separate pop esi/ret for the no-op path; ordinary builds tail-merge the two epilogues (71 vs 73 bytes).
void __fastcall LoFinalOptimizeRet(Tuple *t)
{
    if (!tls_dd08)
        return;
    if (t->src->reg)
        return;
    if (LoFinalIsBranchTarget(t))
        return;
    if (LoFinalIsBranchFallThru(t))
        return;
    t->opcode = MapOpcode(0x213);
}
