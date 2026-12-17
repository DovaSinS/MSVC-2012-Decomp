// Tests on live ranges of symbols and tuples.
#include "color.h"

// @ 0x101bad10 exact
int __fastcall NoOverlappingEnregisterableSyms(tagSYM *sym)
{
    for (tagINTERF *p = sym->interf; p; p = p->next) {
        if (p == (tagINTERF *)sym)
            continue;
        int end = sym->field_24 + sym->field_28;
        if (p->field_28 >= end)
            continue;
        int pend = p->field_24 + p->field_28;
        if (sym->field_28 >= pend)
            continue;
        if (((TupleType *)p)->CanEnreg())
            return 0;
    }
    return 1;
}

// Is the physical register defined by this use used again later?
// @ 0x101bd110 open regalloc: regno in edx vs esi; push esi placement.
int __fastcall UsedAgainPhysreg(Tuple *t)
{
    tagSYM *sym = t->sym;
    if (sym->kind == 2) {
        unsigned reg = sym->phys->regno;
        for (t = t->next; t; t = t->next) {
            if (t->kind == 1) {
                tagSYM *s = t->sym;
                if (s->kind == 2) {
                    tagSYM *p = s->phys;
                    if (p) {
                        if (reg == p->regno) return 1;
                    } else {
                        if (reg == s->regno) return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// @ 0x101b70b0 open layout: separate early-return epilogue merged by compiler.
int __fastcall CanRecalc(Tuple *t)
{
    if (t->opcode == 0x518)
        return 0;
    Tuple *dst = t->dst;
    if (dst->next == 0 && !Tuple::QuerySideEffectDst(dst)) {
        for (Tuple *p = t->src; p; p = p->next) {
            if (Tuple::QuerySideEffectHelper(p, 1))
                break;
            if (p->kind == 1) {
                tagSYM *sym = p->sym;
                if (sym->kind != 2 || (p->flags2 & 0x4000) || (sym->flags & 0x10))
                    break;
            }
        }
        return 1;
    }
    return 0;
}
