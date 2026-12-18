// Finding the next use of a symbol.
#include "fleet/tuple_s045.h"

// @ 0x101e74d0 open regalloc: the original keeps the loop pointer in esi (with push esi/pop esi) and sym in edx, relying on the whole-program link to know FindSrcSym preserves edx. This compiler either saves sym into edi (no ltcg) or keeps the loop pointer in ecx (ltcg with FindSrcSym in the file). Neither gives 44 bytes.
Tuple * __fastcall Tuple::FindNextUseBB(Tuple *t, tagSYM *sym)
{
    for (Tuple *p = t->next; p; p = p->next) {
        if (p->kind == KIND_BLOCK)
            return 0;
        if ((p->flags & TUPLE_IS_INSTR) && Tuple::FindSrcSym(p, sym))
            return p;
    }
    return 0;
}
