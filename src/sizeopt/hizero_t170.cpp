// Late size optimisation: recognising "high bits are zero" tests on leaves.
#include "fleet/tuple_s012.h"

// The colouring state of a symbol, as sizeopt.obj sees it.
extern int __fastcall SzoHiZeros(Tuple *);

struct tagSYM {
    char filler_0[0xc];             // 0x0
    tagSYM *field_c;                // 0xc  next symbol on the list
    tagSYM *field_10;               // 0x10 next on the walk list
    char filler_14[4];              // 0x14..0x17
    int field_18;                   // 0x18
    char filler_1c[8];              // 0x1c..0x23
    int field_24;                   // 0x24
    char filler_28[0xc];            // 0x28..0x33
    tagSYM *field_34;               // 0x34
    unsigned char field_38;         // 0x38 the high-zero count
};

// @ 0x101aa670 exact
int __fastcall SzoFindHighZero(tagSYM *sym, unsigned int high)
{
    tagSYM *p = sym->field_c;
    while (p) {
        if (p->field_24 == 4) {
            if (p->field_38 >= high)
                return 1;
        }
        p = p->field_10;
    }
    return 0;
}

// @ 0x10142fc0 forced 0,2,5,7,3,4,6,1
int __fastcall SzoLeafHiZero(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!kind)
        return 0;
    if (kind > 2) {
        if (kind != 7)
            return 0;
        return SzoHiZeros(t);
    }
    tagSYM *sym = (tagSYM *)t->field_24;
    return sym->field_18 ? sym->field_38 : 0;
}

// @ 0x10141ec0 exact
int __fastcall SzoBaseLeafHiZeros(Tuple *t)
{
    unsigned char kind = t->kind;
    if ((unsigned char)(kind - 1) > 1)
        return 0;
    tagSYM *sym = (tagSYM *)t->field_24;
    if (!sym->field_18)
        return -1;
    tagSYM *base = (tagSYM *)sym->field_c;
    tagSYM *p = (tagSYM *)base->field_18;
    tagSYM *q = p->field_34;
    if (q->field_24 != (int)base)
        return 0;
    return base->field_38;
}
