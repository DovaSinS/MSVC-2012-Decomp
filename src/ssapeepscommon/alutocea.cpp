#include "peepdecls.h"

// @ 0x10077c70 open other: the address-range and bit-test branches and the MakeEa rewrite are not reproduced
int __fastcall PpSsaALUToLea(Tuple *t, Tuple **out)
{
    if (((unsigned short)t->type & 0xfff) < 4)
        return 0;

    tagFUNC *f = tls_state.symTable;
    char *bases = (char *)f + 0x89e4;
    Tuple *src = t->dst;
    if (!src)
        return 0;

    unsigned char k = src->kind;
    if (k != 1)
        return 0;
    if (src->reg && ((RegExtra *)src->reg)->number == (unsigned)bases)
        return 0;

    Tuple *prev = src->prev;
    if (prev) {
        Tuple *r = (Tuple *)src->reg;
        if (!r || r->kind != 1 || !r->reg || r->reg->kind != 1)
            return 0;
        if (((RegExtra *)((RegExtra *)r->reg)->field_c)->number ==
            ((RegExtra *)((RegExtra *)src->reg)->field_c)->number)
            return 0;
    }

    src = t->src;
    if (src->next)
        return 0;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (((RegExtra *)src->reg)->number != (unsigned)bases)
        return 0;

    unsigned op = t->opcode;
    bool simple = (op == 3 || op == 0x29e);
    if (!simple) {
        unsigned char sk = src->kind;
        if (((1u << sk) & 0x66u) == 0)
            return 0;
        if (!IsOperandWithDef(src, 0))
            return 0;
        if (!PpSsaIsAGUOperationCandidate(t))
            return 0;
    }

    Tuple *s = t->src;
    if (op == 3) {
        Tuple *leaf = (Tuple *)s->reg;
        if (!leaf || leaf->kind != 7)
            return 0;
        __int64 disp = (__int64)(unsigned)leaf->field_28 + ((__int64)(unsigned)leaf->field_2c << 32);
        Tuple *base = t->dst;
        if (base->next)
            RemoveDst(t, t->prev);
        TupleType ty; ty.type = (unsigned short)t->type;
        Tuple *ea = MakeEa(0x4fe, ty, (tagSYM *)((RegExtra *)base->reg)->field_c, disp, 0, 0);
        PpSsaTupReplaceSrc(t, s, ea);
        t->opcode = MapOpcode(0x114);
        *out = t->next;
        return 1;
    }

    if (op == 0x29e) {
        if (!SbvTestBit((tagBV *)bases, (unsigned)t->field_20))
            return 0;
    }

    Tuple *d = t->dst;
    if (d->kind != 1 || !d->reg || d->reg->kind != 1)
        return 0;
    if (((RegExtra *)((RegExtra *)d->reg)->field_c)->number ==
        ((RegExtra *)((RegExtra *)s->reg)->field_c)->number)
        return 0;

    *out = t->next;
    return 1;
}
