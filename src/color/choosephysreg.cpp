// build: /GS
// Picking the physical register of one value.
#include "coloring.h"

void __fastcall FlagAsNotReallyLastUseEasy(tagSYM *sym, Tuple *t);
void __fastcall FlagAsNotReallyLastUseHard(tagSYM *sym, Tuple *t);
void __fastcall ColFreeDefLists(tagDEFLIST *list);

// The cost of a register is what the neighbours lose: how often each of them wants it, and 100 times the benefit of a
// neighbour that can have no other. What sym itself wants counts against the cost. The cheapest register wins, the
// first in the order of preference among equals.
// @ 0x101b7110 open
void __fastcall ChoosePhysReg(tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *neighbours)
{
    int cost[353] = { 0 };

    if (neighbours->head) {
        for (unsigned long r = SbvNext(neighbours); r != (unsigned long)-1; r = SbvNext(0)) {
            tagSYM *other = ColGetGlobreg(r);
            int benefit = other->benefit;
            if (benefit > 0) {
                for (tagPref *p = other->prefs; p; p = p->next) {
                    unsigned long reg = p->reg->regno;
                    if (SbvTestBit(other->available, reg))
                        cost[reg] += p->count;
                }
                tagBV *available = other->available;
                if (SbvCount(available) == 1) {
                    for (int only = 0;; only++) {
                        if (SbvTestBit(available, only)) {
                            cost[only] += benefit * 100;
                            break;
                        }
                    }
                }
            }
        }
    }

    for (tagPref *p = sym->prefs; p; p = p->next)
        cost[p->reg->regno] -= p->count;

    unsigned long best = 0;
    int bestCost = 0;
    tagBV *available = sym->available;
    for (int i = 0; tlsContext.regOrder[cls][i]; i++) {
        if (SbvTestBit(available, tlsContext.regOrder[cls][i]) &&
            (!best || cost[tlsContext.regOrder[cls][i]] < bestCost)) {
            best = tlsContext.regOrder[cls][i];
            bestCost = cost[best];
        }
    }

    sym->phys = &tlsContext.regTable[best];
    SbvFree(sym->available);
    sym->available = 0;

    unsigned long regno = sym->regno;
    for (tagBLOCK *b = sym->firstBlock;; b = b->next) {
        if (SbvTestBit(b->touched, regno)) {
            SbvSetBit(b->physTouched, best);
            if (SbvTestBit(b->liveIn, regno))
                SbvSetBit(b->physIn, best);
            if (SbvTestBit(b->liveOut, regno))
                SbvSetBit(b->physOut, best);
        }
        if (b == sym->lastBlock)
            break;
    }

    if (tlsContext.lastUseCopies) {
        for (tagDEFLIST *d = tlsContext.lastUseCopies; d; d = d->next) {
            Tuple *copy = d->tuple;
            if (copy->dst->reg->kind == SYM_PHYSREG) {
                if (copy->dst->reg->base->regno == best)
                    FlagAsNotReallyLastUseEasy(sym, copy);
            } else if (copy->src->reg == sym) {
                if (copy->dst->reg->phys->regno == best)
                    FlagAsNotReallyLastUseHard(sym, copy);
            } else {
                if (copy->src->reg->phys->regno == best)
                    FlagAsNotReallyLastUseHard(copy->src->reg, copy);
            }
        }
        ColFreeDefLists(tlsContext.lastUseCopies);
        tlsContext.lastUseCopies = 0;
    }

    for (unsigned long r = SbvNext(tlsContext.wantSameReg); r != (unsigned long)-1; r = SbvNext(0))
        AddPref(ColGetGlobreg(r), sym->phys);
    SbvFreeList(tlsContext.wantSameReg);
}
