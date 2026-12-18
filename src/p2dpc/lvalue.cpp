#include "fleet/p2dpc_s016.h"

// @ 0x10230d10 open schedule: the original places push ebx / xor ebx,ebx differently; the build zeroes ebx at entry
void DPCCodeEmitter::GenLvalue(Tuple *t)
{
    Tuple *inner = t->dst;                         // 0x34
    int zero = 0;
    unsigned mask = (1U + zero) << inner->kind;
    Tuple *p0 = (Tuple *)inner->field_24;
    if ((mask & 6) != 0 && p0->prev != (Tuple *)zero) {
        GenVarDecl(inner, zero);
        GenVarUse(inner, zero, zero, zero);
    }
    (void)zero;
}
