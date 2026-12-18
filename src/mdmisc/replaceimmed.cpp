// Replace an immediate operand of a tuple with a physical register.
#include "tuple.h"

int __fastcall MdmCanReplaceImmedWithReg(Tuple *a, Tuple *b, tagSYM *sym);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int regno, int zero);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);

struct Sym24 {
    char gap[0x24];
    int regno;                                      // +0x24
};

// @ 0x10141630 open layout: the can-replace test branches the other way, and the sym load is hoisted before it in this build
int __fastcall MdmReplaceImmedWithReg(Tuple *t1, Tuple *t2, tagSYM *sym)
{
    if (!MdmCanReplaceImmedWithReg(t1, t2, sym))
        return 0;

    int low = (unsigned short)t2->type.bits & 0xfff;
    int shift = ((Sym24 *)sym)->regno >> 3;
    Tuple *reg;
    if (low > shift)
        return 0;
    if (low < shift) {
        reg = (Tuple *)RegGetSubReg(sym, low << 3, 0);
    } else {
        reg = Tuple::MakeReg(0x4fb, t2->type, sym, sym);
    }
    ReplaceSrc(t1, t2, reg);
    return 1;
}
