// Reset the high-zero counts of the leaves below a tuple.
#include "fleet/tuple_s012.h"

struct Sym {
    char filler_0[0xc];             // 0x0
    Sym *field_c;                   // 0xc
    Sym *field_10;                  // 0x10
    char filler_14[0x10];           // 0x14..0x23
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    char filler_2c[0xc];            // 0x2c..0x37
    unsigned char field_38;         // 0x38
};

// @ 0x10141ef0 open regalloc: the original keeps the leaf count in edi and the address of field_24 in esi
void __fastcall SzoResetLeafHiZero(Tuple *t)
{
    Sym *sym = (Sym *)t->field_24;
    for (Sym *p = sym->field_c; p; p = p->field_10) {
        int zeros = p->field_38;
        volatile int *at = &p->field_24;
        int diff = *at - p->field_24;
        int n = (p->field_28 != 0 || diff < 0) ? 0 : zeros - diff * 8;
        if (n <= 0)
            break;
        p->field_38 = (unsigned char)n;
    }
}
