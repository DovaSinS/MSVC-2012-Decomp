#include "fleet/p2dpc_s016.h"

// @ 0x1022f9c0 open schedule: the original uses idiv with a pushed constant; the build strength-reduces division by 4
void DPCCodeEmitter::GenDoubleUse(Tuple *t, int isSigned)
{
    tagSYM *sym = (tagSYM *)t->field_24;
    Tuple *name = sym->name;
    int count = sym->size / 4;
    if (isSigned == 0)
        count++;
    GenArrayUse(name, (unsigned)count, 0);
}
