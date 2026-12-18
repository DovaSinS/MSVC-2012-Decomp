// Finding the symbol a reader instruction defines.
#include "fleet/reader_s073.h"

// @ 0x101e1db0 open other: needs whole-program knowledge that FindDstSym leaves edx alone; plain builds spill sym to edi
Tuple *RdrFindDefSymFromTheInstr(Tuple *t, tagSYM *sym)
{
    while (t) {
        if ((t->flags & 1) && Tuple::FindDstSym(t, sym))
            return t;
        t = t->prev;
    }
    return 0;
}
