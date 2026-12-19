// MSIL lowering: control flow and the branches that come out of it.
#include "msil.h"

// @ 0x101ff120 forced frame align pad
// regalloc: original saves opcode with `push ecx`/`pop ecx` in addition to keeping it in edi; our compiler saves only esi and edi.
Tuple *__fastcall MSILLoweredBranch(unsigned long opcode, Tuple *t, Tuple *where,
                                    unsigned int rva, tagLABELOFFSETLIST *labels)
{
    int off = t->field_28;
    Tuple::Free(t);
    Tuple *target = MSILGetTargetLabel(labels, rva + off);
    return Tuple::MakeBranch(opcode, 0, target, 0, 0, Tuple::InsertBefore, where);
}
