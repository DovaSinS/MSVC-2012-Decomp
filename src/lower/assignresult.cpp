// Lowering: assigning a result, widening or narrowing it to the desired type.
#include "tuple.h"

struct tagSYM { char pad[0xc]; tagSYM *field_c; };

tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long a, long b);
Tuple *__fastcall LoConvert(Tuple *t);

// @ 0x10150610 open regalloc: the original keeps `a` in ebx and the masked type in edi and reserves an extra stack slot; every source form here puts them in the opposite registers and the MakeUnary callback comes out as 0
Tuple *__fastcall LoAssignResult(Tuple *t, Tuple *a, Tuple *b)
{
    TupleType type = t->type;
    unsigned short ts = type.bits & 0xfff;
    unsigned short as = a->type.bits & 0xfff;
    void (__fastcall *ins)(Tuple *, Tuple *) = Tuple::InsertBefore;
    if (as == ts)
        return Tuple::MakeUnary(0x13b, type, t, a, ins, b);
    if (as > ts) {
        if (a->reg) {
            tagSYM *sub = RegGetSubReg(a->reg->field_c, (t->type.bits & 0xfff) * 8, 0);
            tagSYM *eq = SymMakeEquiv(a->sym, type, ts, 0);
            Tuple *r = Tuple::MakeReg(0x4fb, type, eq, 0);
            return Tuple::MakeUnary(0x13b, type, t, r, ins, b);
        }
        return LoConvert(Tuple::MakeUnary(0x514, type, t, a, ins, b));
    }
    return Tuple::MakeUnary(0x514, type, t, a, ins, b);
}
