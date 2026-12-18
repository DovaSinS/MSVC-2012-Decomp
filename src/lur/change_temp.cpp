#include "tuple.h"

struct tagSYM;
struct InstrSym { char pad[0x18]; Tuple *field_18; };

extern "C" void __fastcall SymPromoteTmpvar(tagSYM *, int);

// @ 0x101adfd0 open regalloc: the instructions match, but the original reserves 12 bytes of frame and keeps b in edi
// and the loop's next in esi, testing the list head at the top; the build reserves 4 bytes, swaps b/next, and uses a
// bottom-check loop. `and eax,6` vs `test al,6` and the sym->field_18 load/test splitting follow from that.
Tuple *__fastcall LurChangeToTempVar(Tuple *a, Tuple *b)
{
    for (Tuple *t = a->src; t; t = t->next) {
        if (((1 << t->kind) & 6) == 0)
            continue;
        InstrSym *sym = (InstrSym *)t->field_24;
        if (!sym->field_18)
            continue;
        if (Tuple::CmpInstrs(sym->field_18, b) != 0)
            continue;
        TupleType ty = t->type;
        Tuple *tmp = Tuple::MakeTmpVar(ty);
        SymPromoteTmpvar((tagSYM *)tmp->field_24, 1);
        Tuple::MakeUnary(0x510, ty, tmp, t, Tuple::InsertBefore, a);
        Tuple::ReplaceSrc(a, t, tmp);
        return tmp;
    }
    return 0;
}
