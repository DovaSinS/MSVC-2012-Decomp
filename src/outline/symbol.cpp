// Symbol-table helpers used during outlining.
#include "fleet/tuple_s062.h"

struct tagSYMBOL {
    char field_0[0x20];
    int field_20;
    char field_24[0x10];
    unsigned char field_34;
    char field_35[0xa];
    unsigned char field_3f;
};

long __fastcall datalloc(tagSYMBOL *sym);

// @ 0x101df1d0 exact
void __fastcall OtlReallocLocals(void *, tagSYMBOL *sym)
{
    if (sym->field_34 == 1 && (sym->field_3f & 0xe) == 2) {
        sym->field_20 &= ~0x800;
        datalloc(sym);
    }
}
