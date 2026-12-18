#include "fleet/p2dpc_s016.h"

extern char g_103fa598[];

struct SymWrap {
    char pad[0xc];
    void *field_c;
};

// @ 0x10232690 open
void DPCCodeEmitter::GenReinterpreter(Tuple *t)
{
    SymWrap *s = (SymWrap *)t->field_24;
    unsigned tmp = UseArray(0, *(ptrInfo *)s->field_c);
    Tuple *arg;
    if (tmp)
        arg = *(Tuple **)&g_103fa598;
    else
        arg = *(Tuple **)t->field_24;
    GenReinterpreter(arg);
}
