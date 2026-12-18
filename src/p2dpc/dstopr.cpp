#include "fleet/p2dpc_s016.h"

extern char g_103fa598[];

// @ 0x1022f9f0 open
int DPCCodeEmitter::GenDstOprReinterpreter(Tuple *t)
{
    int r = 0;
    unsigned kind = *(unsigned *)((char *)t + 0x10);
    if (UseArray(0, *(ptrInfo *)((tagSYM *)t->field_24)->name)) {
        if (kind != 0x2004)
            g_103fa598;
        else {
            if (*(unsigned *)((tagSYM *)t->field_24)->name != kind)
                GenReinterpreter(t);
            r = 1;
        }
    }
    return r;
}
