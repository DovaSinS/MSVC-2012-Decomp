// CDbgInfoGenerator offset helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dcd10 open schedule: the original keeps the byte pointer in eax and checks it through [eax], this build loads it into al and rotates the loop checks
tagSYM *CDbgInfoGenerator::GetPreRenameSymbol(tagSYM *sym)
{
    tagSYM *a = sym->field_c;
    tagSYM *b = (tagSYM *)a->field_4;
    if (!b)
        return sym;
    unsigned char *p = sym->field_8;
    for (;;) {
        if (*p == 8)
            return sym;
        tagSYM *c = *(tagSYM **)((char *)b + 0x37);
        if (!c)
            return sym;
        if (c != c->field_c)
            return c;
        b = (tagSYM *)c->field_4;
        p = c->field_8;
        if (*p == 7)
            return sym;
    }
}

// @ 0x101dcce0 open regalloc: one load uses [esi+0xc] instead of [edx+0xc] where both hold the same value
long CDbgInfoGenerator::GetNormalizedSymbolOffset(tagSYM *sym)
{
    tagSYM *s = GetPreRenameSymbol(sym);
    tagSYM *first = s->field_c;
    long total = s->field_28 - first->field_28;
    while (s != first) {
        tagSYM *cur = first;
        s = cur;
        first = cur->field_c;
        total += cur->field_28 - first->field_28;
    }
    return total;
}

} // namespace OptDbg
