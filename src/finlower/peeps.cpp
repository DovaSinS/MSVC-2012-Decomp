// Final-lowering peepholes (finlower.obj).
#include "tuple.h"

void __fastcall LoFinalXorRegReg(Tuple *t, int setCC);

// @ 0x101a7ce0 open regalloc: the original keeps t->src in edx and reloads src->next twice; this build uses ecx and one load.
int __fastcall LfTryAnd0ToXorPeep(Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != KIND_REG)
        return 0;
    Tuple *next = src->next;
    if (next->kind != 7)
        return 0;
    if (next->field_2c | (int)next->reg)
        return 0;
    LoFinalXorRegReg(t, 0);
    return 1;
}
