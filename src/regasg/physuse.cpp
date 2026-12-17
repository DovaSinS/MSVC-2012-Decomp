// Look for where a physical register is still needed.
#include "regasg.h"

// @ 0x101e3a70 open regalloc: the original keeps sym, cls, count and the cursor in esi, ebx, edi and edx across the
// loop with no stack slots; the build spills them because the inner search has a second exit at the interval test
int __fastcall RegFindPhysRegUse(Tuple *t, unsigned long reg, Tuple **out)
{
    REGSYM *sym = (REGSYM *)tls_0.regmap[reg];
    int cls = sym->field_c;
    int count = 0;
    Tuple *p = t->next;
    while (p->kind != KIND_BLOCK) {
        ++count;
        if (p->flags & TUPLE_IS_INSTR) {
            for (Tuple *u = *(Tuple **)((char *)p + 0x30); u; u = u->next) {
                if (u->kind != KIND_REG)
                    continue;
                REGSYM *s = (REGSYM *)u->field_28;
                if (s->field_c != cls || u == (Tuple *)sym)
                    continue;
                int send = s->field_28 + s->field_24;
                int tend = sym->field_28 + sym->field_24;
                if (sym->field_28 >= send || s->field_28 >= tend)
                    cls = s->field_c;
                else {
                    cls = sym->field_c;
                    break;
                }
            }
        }
        p = p->next;
    }
    *out = p;
    return count + 1;
}
