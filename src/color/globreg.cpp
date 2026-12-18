// Updating the global registers affected by a split.
#include "fleet/color_main.h"

__declspec(thread) void *tls_115e0[4];

// @ 0x101bcf60 open other: source reconstructs both walks but the compiler emits fs:[0] instead of the original's fs:[0x2c] for the thread-local table, and register allocation differs in the defer path
tagBV *__fastcall UpdateAffectedGlobregs(tagFUNC *func, GLOBREGLASS_ENUM cls, tagSYM *sym, tagBV *affected, tagBV *extra)
{
    tagBV *volatile result = 0;
    tagFUNC *volatile saved_func = func;
    void *volatile table = tls_115e0[cls];
    unsigned bit;

    if (affected->field_0) {
        tagBV *walk = sym->field_14->field_20;
        bit = SbvNext(walk);
        if (bit != (unsigned)-1) {
            tagSYM *gr = ColGetGlobreg(bit);
            SbvClrBit(gr->field_24, sym->field_20);
            if (gr->field_24->field_0 == 0 && (gr->flags_9 & 4)) {
                if (!result) {
                    result = BvAllocPbv(MEMPOOL_9);
                    result->field_4 = 9;
                    SbvSetBit(result, bit);
                    while ((bit = SbvNext(result)) != (unsigned)-1) { }
                }
            }
        }
    }
    SbvFree(affected);
    if (sym) {
        tagSYM *gr = ColGetGlobreg((unsigned)BetterToDefer(sym));
        gr->flags_9 |= 2;
        if ((gr->flags_9 & 4) && !(gr->flags_9 & 8) && CanRecalc(gr->field_40) && gr->field_24->field_0)
            TryToRecalc(gr);
    }
    if (result) {
        InsertAdditionalSplits(saved_func, result, (tagBV *)table);
        tagBV *bv = result;
        bit = SbvNext(bv);
        if (bit != (unsigned)-1) {
            tagSYM *gr = ColGetGlobreg(bit);
            gr->flags_9 |= 2;
            if (!(gr->flags_9 & 8) && CanRecalc(gr->field_40))
                TryToRecalc(gr);
            if (!extra) {
                extra = BvAllocPbv(MEMPOOL_9);
                SbvSetBit(extra, bit);
                extra->field_4 = 9;
            }
            while ((bit = SbvNext(bv)) != (unsigned)-1) { }
        }
    }
    SbvFree(result);
    if (extra && extra->field_0 == 0)
        SbvFree(extra);
    return extra;
}
