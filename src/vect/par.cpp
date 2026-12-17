// Parallelisation / review of symbols.
#include "sym.h"

// @ 0x101e8a20 open other: the original reads the TLS bit vector with the fs:[2c] model, the build with fs:[0]
void __fastcall PAR_ReplaceSymsCallback(tagSYMWALKDATA *walk)
{
    tagSYMWALKDATA *volatile keep_walk = walk;
    tagSYM *sym = walk->field_0;
    tagSYM *volatile keep_sym = sym;
    tagSYM *equiv = sym->field_c;
    tagBV *bv = (tagBV *)tls_f5d8;
    if (SbvTestBit(bv, equiv->field_20)) {
        tagSYM *replacement = equiv->field_40;
        if (equiv == sym)
            keep_walk->field_0 = replacement;
        else
            keep_walk->field_0 = SymMakeEquiv(
                replacement, keep_sym->field_24, keep_sym->field_0,
                (unsigned long)replacement, keep_sym->field_28);
    }
}
