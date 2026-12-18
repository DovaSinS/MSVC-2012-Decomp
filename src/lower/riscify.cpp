// Lowering: turn indirect memory operands into explicit register loads.
#include "fleet/lower_main.h"

// @ 0x10196ab0 forced 0,1,4,8,2,3,5,6/7
void __fastcall LoRiscifyIndir(Tuple *instr, Tuple *t, Tuple *from)
{
    if (t->src && t->src->kind != 1) {
        Tuple *reg = LoMdLoadOprToReg(instr, t->src);
        t->src = reg;
        if (from)
            Tuple::ReplaceSrcMemOpt(instr, from->src, reg);
    }
    if (t->dst && t->dst->kind != 1) {
        Tuple *reg = LoMdLoadOprToReg(instr, t->dst);
        t->dst = reg;
        if (from)
            Tuple::ReplaceSrcMemOpt(instr, from->dst, reg);
    }
}
