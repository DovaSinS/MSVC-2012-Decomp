// MSIL opcodes that branch on a boolean or a comparison.
#include "fleet/tuple_s026.h"

struct tag_TARGETFIXUPLIST;

// @ 0x101fa220 open other: the fixup-list walk and label lookup are not fully reconstructed
Tuple * __fastcall MSILBoolBranch(Tuple *first, unsigned char cond, Tuple *second, Tuple *where,
                                   unsigned int target, tagLABELOFFSETLIST *offsets,
                                   tag_TARGETFIXUPLIST **fixups)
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

// @ 0x101fc4f0 open other: the condition-code decoding and fixup-list walk are not fully reconstructed
Tuple * __fastcall MSILCondBranch(Tuple *first, unsigned char cond, Tuple *second, Tuple *where,
                                   unsigned int target, tagLABELOFFSETLIST *offsets,
                                   tag_TARGETFIXUPLIST **fixups, int extra)
{
    TupleType ty = first->type;
    Tuple *reg = Tuple::MakeTmpReg(ty);
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, first->type, first, &Tuple::InsertBefore, where);
    Tuple *intr = Tuple::MakeIntrinsic(0x50d, ty, reg, u1->dst, 0, 0, 0, 0, &Tuple::InsertBefore, where);
    reg->field_24->definer = intr;
    Tuple *result = Tuple::Copy(reg, MEMPOOL_DEFAULT);
    result->prev = first->prev;
    return result;
// MSIL lowering: control flow and the branches that come out of it.
#include "msil.h"

// @ 0x101ff120 open
// regalloc: original saves opcode with `push ecx`/`pop ecx` in addition to keeping it in edi; our compiler saves only esi and edi.
Tuple *__fastcall MSILLoweredBranch(unsigned long opcode, Tuple *t, Tuple *where,
                                    unsigned int rva, tagLABELOFFSETLIST *labels)
{
    int off = t->field_28;
    Tuple::Free(t);
    Tuple *target = MSILGetTargetLabel(labels, rva + off);
    return Tuple::MakeBranch(opcode, 0, target, 0, 0, Tuple::InsertBefore, where);
}
