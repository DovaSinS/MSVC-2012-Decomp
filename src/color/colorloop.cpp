// build: ltcg
// The colouring loop: one register class after the other, the highest priority first.
#include "coloring.h"

void __fastcall freemem(tagMEMPOOL pool);
void __fastcall SubsumeGlobregs(tagFUNC *func, tagBV **const globregs);
void __fastcall FoldTooCheapDefs(tagFUNC *func, tagBV *globregs);
void __fastcall CreateBlockBvs(tagFUNC *func);
tagBV *__fastcall InitialSplitPoints(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *globregs, int registers);
void __fastcall Spillcosts(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *globregs);
void __fastcall SpillObvious(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *globregs, tagBV *split);
tagBV *__fastcall OrderGlobregs(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *split);
tagSYM *__fastcall RemoveSplitGlobregs(tagSYM *list);
void __fastcall ColProcessSplitGlobregs(tagFUNC *func, tagBV *split, int cls);
tagSYM *__fastcall InsertNewGlobregs(tagBV *globregs, tagSYM *list);
tagBV *__fastcall SpillOrDefer(tagSYM *sym, tagFUNC *func, GLOBREGLASS_ENUM cls);
tagBV *__fastcall HandleCurrUncolorable(tagSYM *sym, GLOBREGLASS_ENUM cls);
tagBV *__fastcall InsertSplitPoints(tagFUNC *func, tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *all, tagBV *neighbours,
                                    tagBV *coloured, int registers);
void __fastcall ChoosePhysReg(tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *neighbours);
tagBV *__fastcall UpdateAffectedGlobregs(tagFUNC *func, GLOBREGLASS_ENUM cls, tagSYM *sym, tagBV *neighbours,
                                         tagBV *split);
void __fastcall RewriteAsReal(tagFUNC *func);

// Never called in practice: it asserts.
__declspec(noinline) int __fastcall BetterToDefer(tagSYM *)
{
    assert(g_1001b2f0, 0x1bd);
}

// @ 0x101b7c60 open
void __fastcall Color(tagFUNC *func)
{
    int cls;
    for (cls = 0; cls < 8; cls++) {
        if (tlsContext.globregsOfClass[cls]->head)
            break;
    }
    if (cls == 8) {
        freemem(MEMPOOL_COLOR);
        freemem(MEMPOOL_COLOR_BV);
        freemem(MEMPOOL_15);
        tlsContext.nothingToColour = 1;
        return;
    }

    tlsContext.nothingToColour = 0;
    tlsContext.freeBlockLists = 0;
    tlsContext.freeDefLists = 0;
    tlsContext.freeGlobLists = 0;
    tlsContext.freeComponents = 0;
    tlsContext.blockCount = 0;
    tlsContext.uncoloured = 0;
    tlsContext.wantSameReg = BvAllocPbv(MEMPOOL_COLOR_BV);
    tlsContext.wantSameReg->pool = MEMPOOL_COLOR_BV;
    SubsumeGlobregs(func, tlsContext.globregsOfClass);
    FoldTooCheapDefs(func, tlsContext.globregsOfClass[0]);
    CreateBlockBvs(func);
    tlsContext.regCount[0] = 0;

    for (int c = 7; c >= 0; c--) {
        if (!tlsContext.globregsOfClass[c]->head)
            continue;

        tagBV *split = InitialSplitPoints(func, (GLOBREGLASS_ENUM)c, tlsContext.globregsOfClass[c], tlsContext.regCount[c]);
        Spillcosts(func, (GLOBREGLASS_ENUM)c, tlsContext.globregsOfClass[c]);
        SpillObvious(func, (GLOBREGLASS_ENUM)c, tlsContext.globregsOfClass[c], split);
        if (split && !split->head) {
            SbvFree(split);
            split = 0;
        }
        tagBV *all = SbvCreateFrom(tlsContext.globregsOfClass[c]);
        SbvFreeList(tlsContext.globregsOfClass[c]);
        split = OrderGlobregs(func, (GLOBREGLASS_ENUM)c, split);
        tagBV *coloured = BvAllocPbv(MEMPOOL_COLOR_BV);
        coloured->pool = MEMPOOL_COLOR_BV;

        while (tlsContext.uncoloured) {
            if (split) {
                tlsContext.uncoloured = RemoveSplitGlobregs(tlsContext.uncoloured);
                ColProcessSplitGlobregs(func, split, c);
                SbvOr(all, tlsContext.globregsOfClass[c]);
                Spillcosts(func, (GLOBREGLASS_ENUM)c, tlsContext.globregsOfClass[c]);
                SpillObvious(func, (GLOBREGLASS_ENUM)c, tlsContext.globregsOfClass[c], 0);
                tlsContext.uncoloured = InsertNewGlobregs(tlsContext.globregsOfClass[c], tlsContext.uncoloured);
                SbvFreeList(tlsContext.globregsOfClass[c]);
                if (!tlsContext.uncoloured)
                    break;
                if (tlsContext.newSplits) {
                    split = tlsContext.newSplits;
                    tlsContext.newSplits = 0;
                    continue;
                }
            }

            tagSYM *sym = tlsContext.uncoloured;
            tlsContext.uncoloured = sym->nextList;
            if (tlsContext.uncoloured)
                tlsContext.uncoloured->prevList = 0;

            if (sym->benefit > 0 ||
                (sym->benefit == 0 && sym->firstBlock == sym->lastBlock && sym->variable->kind != 0xd &&
                 sym->field_28 > 2 && tlsContext.favorSpeed)) {
                if (!(sym->flags & GLOBREG_HAS_REFS))
                    BetterToDefer(sym);
                if (!sym->available->head) {
                    split = HandleCurrUncolorable(sym, (GLOBREGLASS_ENUM)c);
                } else {
                    SbvSetBit(coloured, sym->regno);
                    tagBV *neighbours = BvAllocPbv(MEMPOOL_COLOR_BV);
                    neighbours->pool = MEMPOOL_COLOR_BV;
                    tagBV *newSplit = InsertSplitPoints(func, sym, (GLOBREGLASS_ENUM)c, all, neighbours, coloured,
                                                        tlsContext.regCount[c]);
                    ChoosePhysReg(sym, (GLOBREGLASS_ENUM)c, neighbours);
                    split = UpdateAffectedGlobregs(func, (GLOBREGLASS_ENUM)c, sym, neighbours, newSplit);
                }
            } else {
                split = SpillOrDefer(sym, func, (GLOBREGLASS_ENUM)c);
            }
        }

        SbvFree(coloured);
        SbvFree(all);
    }

    RewriteAsReal(func);
    freemem(MEMPOOL_COLOR);
    freemem(MEMPOOL_COLOR_BV);
    freemem(MEMPOOL_15);
}
