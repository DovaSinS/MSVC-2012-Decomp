// Clearing the use of a tuple in the SSA peepholes.
#include "fleet/bgi_s028.h"

// @ 0x101aecc0 forced 0,5,1,2,3,4,6
void __fastcall PpNullUseTup(Tuple *t)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == 1) {
            tagSYM *sym = (tagSYM *)s->field_24;
            if (sym->field_8 == 3)
                sym->sym->field_3c = 0;
        }
    }
}
