// MSIL opcodes that store a value into an object, field or element.
#include "fleet/tuple_s026.h"

// @ 0x10200d90 open type: the indirect-store type and pointer conversion are not fully reconstructed
Tuple * __fastcall MSILStoreIndir(Tuple *first, TupleType ty, Tuple *value, unsigned char *pdata, int *pint, int extra)
{
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, value);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, value);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x102010a0 open type: the symbol-store conversion chain is not fully reconstructed
Tuple * __fastcall MSILStoreSym(Tuple *first, Tuple *second, Tuple *where)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}

// @ 0x10200e70 open other: the storeobj element-type handling is not fully reconstructed
Tuple * __fastcall MSILStoreObj(Tuple *first, Tuple *second, Tuple *where)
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

// @ 0x10200c80 open type: the field-symbol class test and GC-pointer flag are not fully reconstructed
Tuple * __fastcall MSILStoreField(tagCILMETASCOPE *scope, Tuple *first, Tuple *second, Tuple *third)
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

// @ 0x10200f80 open other: the static-field symbol lookup is not fully reconstructed
Tuple * __fastcall MSILStoreStaticField(tagCILMETASCOPE *scope, Tuple *first, Tuple *second, Tuple *third)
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

// @ 0x10200b40 open other: the element type and index conversion are not fully decoded
Tuple * __fastcall MSILStoreElem(Tuple *first, TupleType ty, Tuple *index, int count)
{
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, index);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, index->type, index, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, u2->dst, 0, 0, 0, &Tuple::InsertBefore, index);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
}
