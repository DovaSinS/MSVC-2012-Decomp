#include "fleet/optdbg_s039.h"

// @ 0x101dcc70 open
// regalloc: compiler puts the kind byte in dl and the pointer p in eax; original uses al and edx
tagSYM * __fastcall OptDbg::CDbgInfoGenerator::GetNormalizedSym(tagSYM *sym)
{
    while (sym) {
        unsigned char k = sym->kind;
        if (k != 4 && k != 5 && k != 7 && k != 8)
            return 0;
        tagSYM *m = sym->field_c;
        tagSYMBOL *p = m->field_4;
        if (!p)
            return 0;
        if (k == 8 && m == m->field_c)
            return 0;
        sym = p->field_37;
        if (sym)
            continue;
        if (!p->field_4)
            return 0;
        k = p->field_35;
        if (!k) {
            sym = (tagSYM *)p;
            continue;
        }
        if (k != 0x24)
            return 0;
        return SSGetBESym(p);
    }
    return 0;
}
