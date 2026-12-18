// Intrinsic recognition used by the uninitialised-variable warnings.
#include "fleet/warn_s075.h"

// @ 0x101eca20 open regalloc: the original keeps the constant 1 in edx and bits in ecx; this compiler uses eax for both
int __fastcall WrnIsEmptyClass(tagSYM *sym, TupleType type)
{
    unsigned short one = 1;
    if (sym->classType != sym)
        return 0;
    if (TupleType::EquivType(type, *g_103f9834))
        return one;
    unsigned long bits = type.bits;
    unsigned long base = (bits >> 12) & 0x1f;
    if (base == 6)
        return one;
    if (base != 7)
        return 0;
    return (unsigned short)bits == one ? one : 0;
}

// @ 0x101eca70 exact
int __fastcall WrnIsMMIntrinProvidesDefOfArg(Tuple *t, Tuple *arg)
{
    if (t->kind != 0x12)
        return 0;
    switch (t->field_48) {
    case 0x1e8:
    case 0x1e9:
    case 0x257:
    case 0x295:
    case 0x296:
    case 0x297:
        return arg == t->src;
    default:
        return 0;
    }
}

// @ 0x101ecab0 exact
int __fastcall WrnIsPackedBitfieldIntrin(Tuple *t)
{
    if (t->kind != 0x12)
        return 0;
    switch (t->field_48) {
    case 0x1c8: case 0x1c9: case 0x1ca: case 0x1cb:
    case 0x268: case 0x269: case 0x26a: case 0x26b:
    case 0x2d7: case 0x2d8: case 0x2d9: case 0x2da:
        return 1;
    default:
        return 0;
    }
}
