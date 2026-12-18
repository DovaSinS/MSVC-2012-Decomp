// Lowering: build the remainder of a division.
#include "fleet/lower_main.h"

extern __declspec(thread) void *tls_113f4;

struct RemSym { char pad[0x20]; int field_20; };

// @ 0x1014d410 open regalloc: the original keeps the tuple in edi, the operand bits in esi and the 0xfff mask in ebx across LoDivBody; every source form here assigns those three values to other registers and moves the rare bits-1 block to the cold area
Tuple * __fastcall LoRem(Tuple *t)
{
    unsigned bits = t->type.bits;
    const unsigned mask = 0xfff;
    Tuple *out;
    if (LoDivBody(t, &out) != 0)
        return out;
    char *base = (char *)tls_113f4;
    tagSYM *sym = (tagSYM *)((bits & mask) == 1 ? base + 0x1324 : base + 0x64);
    RemSym *sub = (RemSym *)RegGetSubReg(sym, (tagSYM *)(void *)((bits & mask) << 3), bits, 0);
    Tuple *reg = Tuple::MakeReg(0x4fb, t->type, sym, (tagSYM *)sub);
    reg->next = t->dst;
    t->dst = reg;
    *(int *)((char *)reg + 0x1c) |= 0x40;
    return t;
}
