// Replacing a shift-and-mask pair with an integer constant when the trailing-bit pattern allows it.
#include "peeps.h"

// @ 0x10196070 open other: the original counts trailing bits with a 64-bit shrd loop and keeps the shift count in ebx;
// a structured version uses a different loop and different scratch registers.
void __fastcall PpBitOp(Tuple *t, unsigned long opcode)
{
    if (tls_dd08)
        return;
    Tuple *src = (Tuple *)t->src;
    if (src->kind != 1)
        return;
    Tuple *masktup = src->next;
    if (!masktup || masktup->kind != 7)
        return;
    if ((t->type.bits & 0xfff) < 4)
        return;

    unsigned lo = masktup->field_28;
    unsigned hi = masktup->field_2c;
    if (opcode == 0x14 && (t->type.bits & 0xfff) == 4) {
        lo = ~lo;
        hi = ~hi;
    }

    int count = 0;
    unsigned __int64 bits = ((unsigned __int64)hi << 32) | lo;
    while (bits && (bits & 1) == 0) {
        bits >>= 1;
        count++;
    }
    if (count < 7)
        return;

    Tuple *def = (Tuple *)t->dst;
    if (!def || !def->next)
        return;
    Tuple *prev = (Tuple *)t->prev;
    if (prev->kind == 0x19 || prev->kind == 0x1a)
        return;

    unsigned char *base = (unsigned char *)tls_113f4;
    if (FindSrcRegInterf(prev, (tagSYM *)(base + 0x89e4)))
        return;
    if (FindDstRegInterf(prev, (tagSYM *)(base + 0x89e4))) {
        prev = prev->next;
        for (;;) {
            if (FindSrcRegInterf(prev, (tagSYM *)(base + 0x89e4)) ||
                FindDstRegInterf(prev, (tagSYM *)(base + 0x89e4)))
                return;
            prev = prev->next;
        }
    }

    TupleType vt = t->type;
    Tuple *c = (Tuple *)MakeIntConst(vt, (unsigned __int64)opcode << count);
    ReplaceSrc(t, t->src, c, 0);
    t->opcode = (int)MapOpcode(opcode);
}
