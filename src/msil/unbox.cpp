// MSIL unbox: make a temporary of a reference type, then wrap the two operands.
#include "fleet/tuple_s026.h"

// The object at Tuple::field_24 has a byte at +0xa used for GC flags.
struct TempRegNode {
    char field_0[0xa];
    unsigned char gcFlags;
    char field_b[0xd];
    Tuple *definer;
};

// @ 0x102012b0 open regalloc: the original saves the tls block pointer in [ebp-4] and reloads the TupleType from it for the second call; this build CSEs the value instead
Tuple * __fastcall MSILUnbox(Tuple *first, Tuple *second, Tuple *where)
{
    Tuple *pFirst = first;
    Tuple *pSecond = second;
    Tuple *saved = pFirst->prev;
    Tuple *reg = Tuple::MakeTmpReg(tls_dca0);
    reg->set_isGcPtrRef(1);
    ((TempRegNode *)reg->field_24)->gcFlags |= 0x40;
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, pFirst->type, pFirst, &Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, pSecond->type, pSecond, &Tuple::InsertBefore, u1);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, tls_dca0, reg, u1->dst, u2->dst,
                                       0, 0, 0x21e, &Tuple::InsertBefore, where);
    ((TempRegNode *)reg->field_24)->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = saved;
    return result;
}
