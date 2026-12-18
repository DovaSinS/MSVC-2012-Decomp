#include "peepdecls.h"

// @ 0x1019e230 open other: the definition-use walk, opcode-table branches and the two FindDstRegInterf/MakeEa rewrites are not reproduced
int __fastcall PpSsaXADD(Tuple *t, Tuple **out)
{
    SsaDefUses *du = tls_state.defUses;
    unsigned id = t->dst->field_14 >> 2;
    unsigned n = du[id].count;
    SsaUse *uses = du[id].list;

    for (unsigned i = 0; i < n; ++i) {
        Tuple *use = (Tuple *)uses[i].sym;
        Tuple *prev = (Tuple *)uses[i].use;
        if (use->opcode == 0xf7 && use->dst->kind == 1) {
            unsigned subId = use->dst->field_14 >> 2;
            if (du[subId].count != 0) {
                Tuple *def = (Tuple *)du[subId].list[0].use;
                unsigned char op = def->opcode;
                if (op == 0x75 || op == 3 || def->field_2c == t->field_2c) {
                    Tuple *chain = t->src->next;
                    Tuple *p = chain ? chain->prev : 0;
                    bool good = p && (p->field_14 & 3) == 2;
                    if (good) {
                        Tuple *q = p->next;
                        good = q && q->opcode == 0x13b && q->src->kind == 1;
                        if (good) {
                            if (q->src->kind == 7)
                                good = false;
                            else
                                good = MscIsTupCopy(q, 0) != 0 && q->src->kind == 7;
                        }
                        if (good) {
                            if (((unsigned)q->src->field_28 & (unsigned)q->src->field_2c) == 0xffffffff)
                                good = false;
                        }
                    }
                    if (good) {
                        tagFUNC *f = tls_state.symTable;
                        Tuple *d1 = FindDstRegInterf(t, (tagSYM *)((char *)f + 0x89e4));
                        Tuple *d2 = FindDstRegInterf(use, (tagSYM *)((char *)f + 0x89e4));
                        PpSsaTupReplaceSpecificDst(t, d2, d1);
                        PpSsaTupRemove(use);

                        if (du[t->dst->field_14 >> 2].count == 0) {
                            RemoveDst(t, t->prev);
                            unsigned dope = Opcode_dope[t->opcode] & 0x10000;
                            if (dope) {
                                Tuple *r = (Tuple *)du[use->dst->field_14 >> 2].list[0].use;
                                if (r->opcode == 0xff && ((Tuple *)r)->src->kind == 7) {
                                    Tuple *leaf = ((Tuple *)r)->src;
                                    __int64 disp = (__int64)leaf->field_28 + ((__int64)leaf->field_2c << 32);
                                    if (disp == 1 && ((r->condition & 0x1f) == 2)) {
                                        t->opcode = MapOpcode(0x124);
                                        if (!du[t->dst->field_14 >> 2].count)
                                            PpSsaTupRemoveSrc(t);
                                    } else {
                                        t->opcode = MapOpcode(0x11f);
                                    }
                                } else {
                                    t->opcode = MapOpcode(0x11f);
                                }
                            }
                            *out = t;
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
