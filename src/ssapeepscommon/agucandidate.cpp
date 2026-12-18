#include "peepdecls.h"

// @ 0x10078c20 open other: the nested interference walks and opcode tests are not reproduced
int __fastcall PpSsaIsAGUOperationCandidate(Tuple *t)
{
    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    if (dst->reg->number == 5)
        return 1;

    Tuple *src = t->src;
    if (!src)
        return 0;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;

    Tuple *prev = src->prev;
    if (!prev)
        return 0;
    if ((prev->field_14 & 3) != 2)
        return 0;
    Tuple *p = prev->next;
    if (p && ((p->opcode == 0x529 || p->opcode == 0x114)))
        return 0;

    unsigned idx = prev->field_14 >> 2;
    SsaDefUses *du = &tls_state.defUses[idx];
    if (du->count == 0)
        return 0;
    for (unsigned i = 0; i < du->count; ++i) {
        Tuple *u = (Tuple *)du->list[i].use;
        if ((u->flags & 0x80) == 0)
            return 0;
    }

    Tuple *q = src->next;
    unsigned idx2 = q->field_14 >> 2;
    SsaDefUses *du2 = &tls_state.defUses[idx2];
    if (du2->count == 0)
        return 0;
    for (unsigned j = 0; j < du2->count; ++j) {
        Tuple *u = (Tuple *)du2->list[j].use;
        if ((u->flags & 0x80) == 0)
            return 0;
        if (u->opcode != 0x529)
            return 0;
        if ((int)u->field_2c != (int)t->field_2c)
            return 0;

        Tuple *r = u->dst;
        unsigned idx3 = r->field_14 >> 2;
        SsaDefUses *du3 = &tls_state.defUses[idx3];
        if (du3->count == 0)
            return 0;
        for (unsigned l = 0; l < du3->count; ++l) {
            Tuple *x = (Tuple *)du3->list[l].use;
            if ((x->flags & 0x80) == 0)
                return 0;
        }
    }

    if (((FlagByte *)tls_state.pDccc)->flags & 0x40)
        return 1;

    Tuple *base = (Tuple *)t->field_2c;
    Tuple *op = base->next;
    if (op == (Tuple *)base->field_14)
        return 1;
    if (!(op->flags & 1))
        return 1;
    unsigned o = op->opcode;
    if (o >= 4 && o <= 9)
        return 1;
    if (o > 0xed && o <= 0xf0)
        return 1;
    if (o <= 0x29e)
        return 1;
    if (o <= 0x2a2)
        return 1;
    return 0;
}
