#include "peepdecls.h"

extern unsigned char __fastcall Tuple_get_kind(Tuple *);
extern tagSYM *__fastcall Tuple_get_reg(Tuple *);

// @ 0x100dd970 open other: the opcode jump table and the reordered interf/range tests are not reproduced
Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c)
{
    tagFUNC *f = tls_state.symTable;
    if (tls_state.mode == 1) {
        if (c->kind == 1 && c->reg && c->reg->kind == 1) {
            unsigned n = ((RegExtra *)((RegExtra *)c->reg)->field_c)->number;
            if (n == (unsigned)f->field_4bc || n == (unsigned)f->field_458 || n == (unsigned)f->field_520)
                return 0;
        }
        return 0;
    }

    if (c->kind == 6 && c->reg && c->reg->kind == 6)
        return 0;

    int found = 0;
    for (; a; a = a->next) {
        if (a == b->next)
            return found ? a : 0;

        int skip = 0;
        if (Tuple_get_kind(c) == 1) {
            tagSYM *r = Tuple_get_reg(c);
            tagSYM *rr = r ? Tuple_get_reg((Tuple *)r) : 0;
            if (rr && rr->field_c == 1)
                skip = 1;
        }

        if (!skip && (a->kind == 0x14 || a->opcode == 0x548 || a->opcode == 0x54a))
            skip = 1;

        if (!skip && Tuple_get_kind(c) == 1) {
            tagSYM *r = Tuple_get_reg(c);
            tagSYM *rr = r ? Tuple_get_reg((Tuple *)r) : 0;
            if (rr && rr->field_c == 1 && a->kind == 0x14)
                skip = 1;
        }

        if (!skip && !(a->flags & 1)) {
            if (a->opcode == 0x577)
                skip = 1;
            else if ((a->opcode >= 0x548 && a->opcode <= 0x589) ||
                     (a->opcode >= 0x577 && a->opcode < 0x57e))
                skip = 1;
        }

        if (!skip && a->dst) {
            if (ItfPartialInterf(a->dst, c)) {
                if (found)
                    return a;
                found = 1;
            } else if (!found && a->dst->next) {
                a = a->dst->next;
                continue;
            }
        }

        if (!skip && a->dst && a->dst->reg) {
            Tuple *s = (Tuple *)a->dst->reg;
            if (!ItfPartialInterf(s, c)) {
                if (a->dst->dst && ItfPartialInterf(a->dst->dst, c))
                    return a;
            } else {
                return a;
            }
        }

        if (!skip && a->kind == 6 && a->reg) {
            if (PpSsaIndir1Overlaps2(a, c))
                return a;
        }
    }
    return 0;
}
