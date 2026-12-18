// MSIL opcodes that compute an address of an array element or a field.
#include "fleet/tuple_s026.h"

// @ 0x101fd4c0 open other: the array bounds-check and element-size expression are not fully reconstructed
Tuple * __fastcall MSILGenArrayElemAddress(Tuple *first, Tuple *second, Tuple *third, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, second->type, second, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x101fd840 open other: the field-offset and metadata-token conversion are not fully reconstructed
Tuple * __fastcall MSILGenFieldAddress(tagCILMETASCOPE *scope, Tuple *first, Tuple *second, Tuple *third, int offset)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, third);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, third);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}
