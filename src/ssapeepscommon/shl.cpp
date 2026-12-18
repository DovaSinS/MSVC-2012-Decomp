#include "peepdecls.h"

// @ 0x1019a890 open other: the immediate-range tests, interference checks and rewrite sequence are not reproduced
int __fastcall PpSsaShl(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    unsigned char k = src->kind;
    if (k != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    if (((RegExtra *)src->reg)->number != ((RegExtra *)dst->reg)->number)
        return 0;

    Tuple *d = dst->next;
    if (!d || d->kind != 7)
        return 0;
    if ((int)d->field_2c < 0)
        return 0;
    if ((int)d->field_2c > 0 && (unsigned)d->field_28 >= 0x1f)
        return 0;

    __int64 sh = (__int64)(((unsigned short)t->type & 0xfff) * 8);
    if ((int)d->field_2c != (int)(sh >> 32) || (unsigned)d->field_28 >= (unsigned)sh)
        return 0;
    if ((int)d->field_2c < 0)
        return 0;

    tagFUNC *f = tls_state.symTable;
    Tuple *found = FindDstRegInterf(t, (tagSYM *)((char *)f + 0x89e4));
    Tuple *r = (Tuple *)found->reg;
    unsigned idx = ((RegExtra *)r)->number >> 2;
    if (tls_state.defUses[idx].count != 0)
        return 0;

    Tuple *prev = 0;
    if (!IsOperandWithDef(dst, &prev))
        return 0;
    Tuple *def = 0;
    if (!PpSsaFindDef(dst, &def))
        return 0;
    if (def->opcode != 0x21a && def->opcode != 0x28a)
        return 0;

    Tuple *s = (Tuple *)def->src->reg;
    if (!s || s->kind != 7)
        return 0;
    if ((unsigned)s->field_28 != (unsigned)d->field_28 ||
        (unsigned)s->field_2c != (unsigned)d->field_2c)
        return 0;

    Tuple *found2 = FindDstRegInterf(def, (tagSYM *)((char *)f + 0x89e4));
    unsigned idx2 = ((RegExtra *)((Tuple *)found2->reg))->number >> 2;
    if (tls_state.defUses[idx2].count != 0)
        return 0;
    if (tls_state.defUses[((RegExtra *)def->dst->reg)->number >> 2].count != 1)
        return 0;

    t->opcode = MapOpcode(0xa);
    PpSsaTupReplaceSrc(t, dst, src);
    PpSsaTupRemove(def);
    Tuple *leaf = (Tuple *)t->src->reg;
    __int64 wide = allshl((__int64)((unsigned)leaf->field_28) +
                          ((__int64)((unsigned)leaf->field_2c) << 32), 0xffffffff);
    TupleType ty; ty.type = 0;
    Tuple *c = MakeIntConst(ty, wide);
    ReplaceSrc(t, (Tuple *)t->src->reg, c);
    *out = t;
    return 1;
}
