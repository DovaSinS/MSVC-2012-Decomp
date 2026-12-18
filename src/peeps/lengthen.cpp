// Lengthening immediates, SSA peepholes.
#include "tuple.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 0x08
    char pad_9[3];
    tagSYM *sym;                                    // 0x0c
    char pad_10[0x28];
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
};

struct TypeBuilder {
    unsigned bits;
    void __thiscall Init(int base, int width, int extra);
};
extern tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType *type, int width, int extra);
extern int __fastcall FixIval(Tuple *t, int lo, int hi, int extra, int *out);

// @ 0x101a26d0 open other: the original threads the new TupleType through several stack slots and calls Init/SymMakeEquiv/FixIval with whole-program calling conventions; this source has the same data flow but a different register and frame layout
void __fastcall PpLengthenImmeds(Tuple *t)
{
    Tuple *dst = t->dst;
    if (dst->kind != KIND_REG || dst->field_28 == 0)
        return;
    tagSYM *old = (tagSYM *)dst->sym;
    if (old->kind != 3 || old->sym != old)
        return;
    TupleType type;
    ((TypeBuilder *)&type)->Init((int)t->type.BaseType(), 4, 0);
    t->type = type;
    dst->type = type;
    tagSYM *newsym = SymMakeEquiv(old, &type, 4, 0);
    dst->sym = (tagSYM *)newsym;
    Tuple *src = t->src;
    int unused;
    int v = FixIval(src, src->field_28, src->field_2c, 0, &unused);
    unused = src->field_28;
    src->field_28 = v;
    newsym->field_38 = old->field_38;
    newsym->field_3c = old->field_3c;
    newsym->field_40 = old->field_40;
    newsym->field_44 = old->field_44;
}
