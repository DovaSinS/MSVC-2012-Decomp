#include "peepdecls.h"

// @ 0x100763a0 open other: the operand checks and the unlink/copy/retype rewrite are not reproduced byte for byte
int __fastcall PpSsaMoveUseUp(Tuple *t, Tuple **out)
{
    if (tls_state.mode == 1)
        return 0;

    Tuple *src = t->dst;
    unsigned char k = src->kind;
    if (k != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (!IsOperandWithDef(src, 0))
        return 0;

    Tuple *dst = t->src;
    unsigned char dk = dst->kind;
    if (dk != 1 && dk != 7)
        return 0;
    if (dk == 1 && (!dst->reg || dst->reg->kind != 1))
        return 0;

    Tuple *def = 0;
    if (!PpSsaFindDef(src, &def) || !def)
        return 0;
    unsigned idx = def->field_14 >> 2;
    if (tls_state.defUses[idx].count != 1)
        return 0;

    Tuple *d = (Tuple *)tls_state.defUses[idx].list[0].use;
    if ((unsigned)d->field_2c != (unsigned)src->field_2c)
        return 0;
    if (((unsigned short)d->type & 0xfff) > ((unsigned short)src->type & 0xfff))
        return 0;
    if (((unsigned)src->type & 0x1f000) == 0x5000)
        return 0;
    if (dst->opcode == 0x161)
        return 0;

    if (src->flags & 1) {
        if (src->kind != 0xc || src->opcode == 0x529 || src->opcode == 0x52a)
            return 0;
    }

    Tuple *srcNext = src->dst;
    if (!srcNext)
        return 0;
    if (((1u << srcNext->kind) & 0x66u) == 0)
        return 0;

    if (dk == 7) {
        if (dst->field_2c < 0 || dst->field_2c > 0 || (unsigned)dst->field_28 > 0xff)
            return 0;
        if (!MdmCanReplaceRegWithImmed(t, dst, 0))
            return 0;
    } else {
        if (!MdmCanReplaceOperandWithReg(t, dst, 0))
            return 0;
        if (dst->next == src) {
            return 0;
        }
        if (!ItfMovableInRange(src, dst->prev))
            return 0;
    }

    Unlink(src);
    InsertAfter(src, dst);

    TupleType ty; ty.type = (unsigned short)dst->type;
    Tuple *copy = Copy(t, 0);
    Tuple *retyped = SzoRetypeLeaf(copy, ty, 0);
    PpSsaTupReplaceSrc(t, dst, retyped);
    PpSsaTupRemove(t);
    *out = src;
    return 1;
}
