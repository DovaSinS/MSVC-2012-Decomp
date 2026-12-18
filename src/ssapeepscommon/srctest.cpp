#include "peepdecls.h"

// @ 0x1007fd00 open other: the opcode switch, condition-code table and forward-propagation rewrite are not reproduced
int __fastcall PpSsaSrcTest(Tuple *t, Tuple **out)
{
    if (tls_state.mode == 1)
        return 0;

    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    Tuple *d = src->next;
    if (!d || d->kind != 1 || !d->reg || d->reg->kind != 1)
        return 0;
    if (d->reg->number != src->reg->number)
        return 0;

    unsigned char k = src->kind;
    if (((1u << k) & 0x66u) == 0)
        return 0;
    if (k == 1 && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return 0;
    if (!src->prev)
        return 0;

    unsigned idx = t->dst->field_14 >> 2;
    if (tls_state.defUses[idx].count != 1)
        return 0;
    Tuple *use = (Tuple *)tls_state.defUses[idx].list[0].use;
    if (!use->next)
        return 0;

    unsigned char cc = CCPTupCondcode(use);
    Tuple *def = 0;
    if (!PpSsaFindDef(src, &def))
        return 0;

    unsigned dval = ((unsigned short)def->type & 0xfff);
    unsigned tval = ((unsigned short)t->type & 0xfff);
    if (dval < tval)
        return 0;

    int which = 0;
    unsigned op = def->opcode;
    if (op >= 0x15b) {
        if (op <= 0x15c) {
            which = 0;
        } else if (op == 0x15d) {
            which = 1;
        } else if (op <= 0x15f) {
            which = 0;
        } else if (op <= 0x161) {
            which = 0;
        } else if (op == 0x162) {
            which = 0;
        } else {
            return 0;
        }
    } else {
        return 0;
    }

    Tuple *dsrc = def->src;
    if (!dsrc || dsrc->kind != 1 || !dsrc->reg || dsrc->reg->kind != 1)
        return 0;
    unsigned char c = cc;
    if ((unsigned)(c - 1) > 0xd)
        return 0;

    if (which) {
        if (((unsigned short)dsrc->type & 0xfff) > ((unsigned short)src->type & 0xfff))
            return 0;
    }

    if (PpDstUse(def, dsrc))
        return 0;
    if (!PpCanPropagateForward(def, dsrc, t))
        return 0;

    Tuple *dr = (Tuple *)def->src;
    t->type = dr->type;
    dr->type = t->type;
    Tuple *ds = def->src->next;
    if (ds)
        ds->type = t->type;

    PpSsaTupReplaceSrc(t, (Tuple *)def->src, src);
    PpSsaTupReplaceSrc(t, (Tuple *)def->src->next, src);

    Tuple *rd = (Tuple *)def->reg;
    if (tls_state.defUses[((RegExtra *)rd)->number >> 2].count == 0) {
        *out = t;
        return 1;
    }
    return 0;
}
