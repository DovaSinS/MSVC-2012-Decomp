#include "peepdecls.h"

// @ 0x10077f70 open other: the operand-pair tests, cold tests and the definition-list rewrite are not reproduced byte for byte
int __fastcall PpSsaTryRemoveMOV(Tuple *t, Tuple **out)
{
    if (tls_state.mode == 1)
        return 0;

    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;

    unsigned srcNum = ((RegExtra *)((RegExtra *)src->reg)->field_c)->number;
    unsigned dstNum = ((RegExtra *)((RegExtra *)dst->reg)->field_c)->number;

    Tuple *dstPrev = 0, *srcPrev = 0;
    if (!IsOperandWithDef(dst, &dstPrev) || !IsOperandWithDef(src, &srcPrev))
        return 0;

    bool foundDef = false;
    if (src->next) {
        if (((FlagByte *)tls_state.p850)->flags & 0x40) {
            if (((RegExtra *)src->reg)->field_c == (void *)dstNum)
                return 0;
        }
    } else {
        if (((FlagByte *)((char *)tls_state.pDccc))->flags & 0x4000000)
            return 0;
        foundDef = true;
    }

    if (!foundDef) {
        if (dstNum != srcNum) {
            if (!PpSsaCanRewrite(t, src, dst))
                return 0;
            *out = t;
            return 1;
        }

        if (!MscIsTupCopy(t, 1))
            return 0;
        if (((unsigned short)src->type ^ (unsigned short)dst->type) & 0xfff)
            return 0;
        if (((RegExtra *)dst->reg)->number != ((RegExtra *)src->reg)->number)
            return 0;

        if (!IsOperandWithDef(dst, &dstPrev) || !IsOperandWithDef(src, &srcPrev))
            return 0;
    }

    Tuple *def = 0;
    if (!PpSsaFindDef(dst, &def))
        return 0;

    SsaDefUses &uses = tls_state.defUses[src->field_14 >> 2];
    if (uses.count == 0)
        return 0;
    for (unsigned i = 0; i < uses.count; ++i) {
        if (uses.list[i].use == uses.list[i].sym)
            continue;
        Tuple *u = uses.list[i].use;
        SsaRemoveAllUses(u);
        Tuple *first = (Tuple *)uses.list[i].sym;
        *((Tuple **)first + 6) = def;    // field_18: reaching definition
        SsaAddAllUses(u);
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
