// Lowering: making a temporary register operand.
#include "fleet/lower_main.h"

// @ 0x10046c20 forced 0,1,3/2
Tuple * __fastcall LoMakeTmpVarReg(TupleType type)
{
    tagSYM *sym = SymMakeTmpVar(type);
    TupleType ty = type;
    Tuple *t = Tuple::Allocate(0x2c, MP_HEAP);
    if (t) {
        t->kind = 1;
        *(void **)t = &g_1002bad4;                 // RegTuple's vtable
    } else {
        t = 0;
    }
    t->opcode = MapOpcode(0x4fb);
    t->field_28 = 0;
    t->type = ty;
    t->field_24 = (int)sym;
    return t;
}
