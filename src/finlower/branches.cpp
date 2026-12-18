// Branch-target and fall-through tests on the final instruction (finlower.obj).
#include "tuple.h"

int __fastcall LoFinalIsBranchTarget(Tuple *t);

// @ 0x100b5760 layout
int __fastcall LoFinalIsBranchFallThru(Tuple *t)
{
    Tuple *p = Tuple::FindPrevInstr(t);
    if (!p)
        return 0;
    if (p->kind != 0x11)
        return 0;
    if (p->field_3c)
        return 1;
    unsigned op = p->opcode;
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op >= 0x71d)
        return 0;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return 0;
    return 1;
}
