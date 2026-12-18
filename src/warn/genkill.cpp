// Gen/kill of uninitialised-variable warnings.
#include "fleet/warn_s075.h"

// @ 0x101ecb80 open frame: the compiler sinks push esi/edi and puts the TupleType argument in a dead arg slot
void __fastcall WrnUninitGenKillSrcSym(Tuple *a, Tuple *b, tagBV *bv1, tagBV *bv2, int flag)
{
    if (flag != 0)
        return;
    volatile TupleType type = b->type;
    tagSYM *sym = b->field_24;
    if (!WrnIsEmptyClass(sym, *(TupleType *)&type)) {
        unsigned long idx = sym->field_38;
        if (idx != 0) {
            tls_11558[idx] = sym;
            sym = sym->classType;
            tls_11558[sym->field_38] = sym;
            SbvSetBit(bv2, idx);
            *(unsigned char *)&a->field_24 |= 1;
        }
    }
}
