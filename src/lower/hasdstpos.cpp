// Lowering: make sure a destination position holds a register of the required class.
#include "fleet/lower_main.h"

extern int g_103fa6fc;

struct PosSym { tagSYM *field_0; };

// @ 0x1019cbe0 open layout: the original reserves two words with push ecx / push ecx (restored by leave) and moves the destination-validation block to the cold area; every source form here inlines that block and drops the two words
void __fastcall LoMdHasDstInPos(int pos, Tuple *t, tagSYM *sym)
{
    Tuple *dst = t->dst;
    for (int i = pos - 1; i > 0; i--)
        dst = dst->next;
    if (dst) {
        unsigned char kind = dst->kind;
        if (((1u << kind) & 6) != 0) {
            if (dst->type.bits == (unsigned)g_103fa6fc)
                return;
            if (kind != 6)
                return;
        }
    }
    Tuple *reg = Tuple::MakeReg(0x4fb, t->type, sym, ((PosSym *)sym)->field_0);
    if (pos == 1) {
        reg->next = t->dst;
        t->dst = reg;
    } else {
        Tuple *prev = t->dst;
        for (int i = pos - 2; i > 0; i--)
            prev = prev->next;
        reg->next = prev->next;
        prev->next = reg;
    }
    *(int *)((char *)reg + 0x1c) |= 0x40;
}
