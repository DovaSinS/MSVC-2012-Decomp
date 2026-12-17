#include "ssa.h"

// The opcode byte used by the register operand of an instruction.
struct RegOp {
    unsigned char pad[8];           // 0x00
    unsigned char opcode;           // 0x08
};

// Rewrite a vmread of a register into a plain move when its single use allows it.
// @ 0x10220d60 open regalloc: the original keeps three locals and the constant one in ebx, and keeps the two mask tests apart; the build folds them
int __fastcall PpSsaVmread(Tuple *t, Tuple **out)
{
    Tuple *dst = t->field_34;
    unsigned char kind = dst->kind;
    Tuple *op = (Tuple *)dst->field_28;
    if (kind != 1 || !op || ((RegOp *)op)->opcode != 1) {
        if (kind != 2)
            return 0;
    }
    if (((1 << kind) & 6) == 0) {
        if (((1 << kind) & 0x60) == 0)
            return 0;
    }
    if (kind == 1) {
        Tuple *inner = (Tuple *)dst->field_28;
        if (inner && ((RegOp *)inner)->opcode == kind) {
            if (RegAttrib[inner->field_20] & 4)
                return 0;
        }
    }
    if (!dst->prev)
        return 0;
    unsigned defNo = dst->field_14 >> 2;
    SsaDefUses *uses = &tls_114cc[defNo];
    if (uses->count != 1)
        return 0;
    Tuple *use = uses->list[0].use;
    if (use->opcode != 0x13b)
        return 0;
    if (((use->type ^ dst->type) & 0xfff) != 0)
        return 0;
    if (use != t->next)
        return 0;
    SsaRemoveAllUses(t);
    SsaRemoveAllUses(use);
    Tuple *useDst = (Tuple *)use->field_34;
    unsigned char k = useDst->kind;
    if (((1 << k) & 6) == 0) {
        if (((1 << k) & 0x60) == 0) {
            Tuple::ReplaceDst(t, dst, useDst);
            Tuple::Remove(use, 0);
            SsaAddAllUses(t);
            *out = t;
            return 1;
        }
    }
    if (k == 1) {
        Tuple *op2 = (Tuple *)useDst->field_28;
        if (op2 && ((RegOp *)op2)->opcode == k) {
            if (RegAttrib[op2->field_20] & 4) {
                Tuple::ReplaceDst(t, dst, useDst);
                Tuple::Remove(use, 0);
                SsaAddAllUses(t);
                *out = t;
                return 1;
            }
        }
    }
    if (!useDst->prev) {
        Tuple::ReplaceDst(t, dst, useDst);
        Tuple::Remove(use, 0);
        SsaAddAllUses(t);
        *out = t;
        return 1;
    }
    PpSsaTupReplaceDst(t, useDst);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
