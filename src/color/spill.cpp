// Decisions about spilling or deferring a pseudo-register.
#include "fleet/color_main.h"

// @ 0x101bb570 open other: the second decision folds two equal reads of a field into one, and the loop lands in the middle of the defer path, not at its top; also CorrectDeadBits' unused second argument needs the whole-program link, which changes the TLS access model
tagBV *SpillOrDefer(tagSYM *sym, tagFUNC *func, GLOBREGLASS_ENUM regclass)
{
    if (!(sym->flags_a & 1)) {
        if (RestrictToReg(sym)) {
            sym->field_18 = tls_da20;
            if (tls_da20)
                tls_da20->field_1c = sym;
            tls_da20 = sym;
            return 0;
        }
    }
    tagBV *bv = 0;
    for (;;) {
        unsigned char f9 = sym->flags_9;
        if (!(f9 & 0x40) && tls_da20) {
            sym->flags_9 = f9 | 0x40;
            tls_da20 = InsertByBenefit(tls_da20, sym);
        } else {
            unsigned char cl = sym->flags_a & 1;
            if (cl || (sym->field_2c != sym->field_30 && sym->field_38 > cl)) {
                if (cl)
                    ForceNoAirlocks(sym);
                else
                    ForceSingleBlockLives(sym);
                sym->field_18 = tls_da20;
                if (tls_da20)
                    tls_da20->field_1c = sym;
                tls_da20 = sym;
                bv = BvAllocPbv(MEMPOOL_9);
                bv->field_4 = 9;
                SbvSetBit(bv, sym->field_20);
                sym->flags_9 |= 2;
                unsigned char bl = sym->field_4->field_8 == 0xd;
                unsigned char dl = sym->flags_a & 1;
                if (sym->field_44 <= 0 && !dl &&
                    sym->field_2c != sym->field_30 && sym->field_38 > dl &&
                    bl == (unsigned char)(sym->field_4->field_8 == 0xd) &&
                    (sym->flags_9 & 0x40)) {
                    if (dl)
                        ForceNoAirlocks(sym);
                    else
                        ForceSingleBlockLives(sym);
                    SbvSetBit(bv, sym->field_20);
                    sym->flags_9 |= 2;
                }
            } else {
                ColSpill(func, sym);
                CorrectDeadBits(func, regclass);
            }
        }
        sym = sym->field_18;
        if (!sym)
            break;
    }
    return bv;
}
