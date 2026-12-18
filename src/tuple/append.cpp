// Helpers that append operands.
#include "fleet/tuple_s045.h"

struct InstrSym {
    int f0, f1, f2;
    void *ptr_c;
    int f10, f11;
    Tuple *def;
};

extern void __fastcall SymSetSyDef(tagSYM *, Tuple *);

// @ 0x101e7320 open regalloc: the original saves the incoming ecx (push ecx / pop ecx) and makes a full call to SymSetSyDef with a jump over the other arm; this compiler keeps t in edi and tail-calls. Neither ltcg nor any /O option changed the choice.
void __fastcall Tuple::AppendTmpregDst(Tuple *t, Tuple *sym)
{
    Tuple::AppendDst(t, sym);
    InstrSym *s = (InstrSym *)sym->field_24;
    if (!*(int *)((char *)s->ptr_c + 0x10))
        s->def = t;
    else
        SymSetSyDef((tagSYM *)s, t);
}
