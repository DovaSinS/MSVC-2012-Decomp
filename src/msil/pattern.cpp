// Lowering of MSIL opcodes that wrap values in intrinsic tuples.
#include "fleet/tuple_s026.h"

// The object at Tuple::field_24 has a word at +0x18 used for the definer.
struct TempRegNode {
    char field_0[0x18];
    Tuple *definer;
};

// @ 0x101ff4d0 open regalloc: the original spills the first operand to [ebp-8] and builds the TupleType argument with a reserve-and-store pair; this build keeps it in a register
Tuple * __fastcall MSILMakeRefAny(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty;
    Tuple *saved = first->prev;
    ty.Init(TY_I4, 8, (TyFEAlign)(int)first);
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, u1, u1->dst, u2->dst,
                                       0, 0, 0xbab, &Tuple::InsertBefore, where);
    ((TempRegNode *)reg->field_24)->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = saved;
    return result;
}
