#include "peepdecls.h"

// @ 0x100e7fc0 open other: the opcode dispatch, 64-bit range tests and MakeEa rewrite sequence are not reproduced
int __fastcall PpSsaRewriteByLea(Tuple *t)
{
    tagFUNC *f = tls_state.symTable;
    Tuple *found = FindDstRegInterf(t, (tagSYM *)((char *)f + 0x89e4));
    if (tls_state.defUses[found->field_14 >> 2].count != 0)
        return 0;

    unsigned op = t->opcode;
    Tuple *s = t->src;
    Tuple *leaf = s->next;
    int lo = 0, hi = 0;
    TupleType ty; ty.type = (unsigned short)t->type;

    if (op == 3 || op == 0xf7 || op == 0x75 || op == 0x29e) {
        if (leaf->kind != 7)
            return 0;
        lo = leaf->field_28;
        hi = leaf->field_2c;
        if (op == 0x29e && lo == 1 && hi == 0)
            return 0;
        if (tls_state.mode && s->kind == 1 && s->reg && s->reg->kind == 1) {
            unsigned sn = s->reg->number;
            unsigned ln = leaf->reg ? leaf->reg->number : 0;
            if (sn == ln)
                return 0;
            if (sn == 6 || sn == 0x16 || sn == 0xe)
                return 0;
            if (ln == 6 || ln == 0x16 || ln == 0xe)
                return 0;
        }
    } else {
        return 0;
    }

    if (hi < -1 || hi > 0)
        return 0;
    if (hi == -1 && (unsigned)lo < 0x80000000u)
        return 0;
    if (hi == 0 && (unsigned)lo > 0x7fffffffu)
        return 0;

    if (((unsigned short)t->type & 0xfff) < 8)
        return 0;

    if (s->reg && s->reg->kind == 1)
        PpSsaRetypeReg(s, ty);

    if (!leaf)
        return 0;

    Tuple *base = 0;
    if (leaf->kind == 7) {
        base = MakeEa(0x4ff, ty, (tagSYM *)((RegExtra *)s->reg)->field_c, lo, 0, 0);
        if (!base)
            return 0;
        ((Tuple *)base->src)->field_14 &= 0xfffffffc;
        set_ssa_DefNo((Tuple *)base->src, 0);
        Tuple *r = (Tuple *)base->src->reg;
        if (r)
            r->prev = (Tuple *)((Tuple *)s->reg)->prev;
        set_ssa_DefNo((Tuple *)base->dst, 0);
    }

    SsaRemoveAllUses(t);
    RemoveDst(t, found);
    if (s->next)
        RemoveSrc(t, s);
    ReplaceSrc(t, s, base);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(0x114);
    PpSsaRetypeReg(t->dst, ty);
    t->type = (unsigned short)t->type;
    return 1;
}
