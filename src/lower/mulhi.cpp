// build: ltcg
// Lowering: build the high half of a multiply.
#include "fleet/lower_main.h"

struct MulHiSym { char pad[0x20]; int field_20; };
extern __declspec(thread) void *tls_113f4;

// @ 0x101a9c30 open regalloc: the original caches the operand bits in ebx across the MapOpcode call and keeps the tuple in edi, feeding MapOpcode's result straight into a stack-built TupleType; every source form here either keeps the tuple in ebx or reloads the bits after the call
Tuple * __fastcall LoMulHi(Tuple *t)
{
    unsigned long op = 0x163;
    if (t->type.BaseType() != 2)
        op -= 0x6f;
    t->opcode = MapOpcode(op);
    Tuple *oldDst = t->dst;
    unsigned bits = t->type.bits;
    MulHiSym *sym = (MulHiSym *)((char *)tls_113f4 + 0x64);
    MulHiSym *sub = (MulHiSym *)RegGetSubReg((tagSYM *)sym, (tagSYM *)(void *)((bits & 0xfff) << 3), bits, 0);
    Tuple *reg = Tuple::MakePhysReg((unsigned long)sub->field_20, g_103fa7b8);
    *(int *)((char *)reg + 0x1c) |= 0x40;
    reg->next = oldDst;
    t->dst = reg;
    return t;
}
