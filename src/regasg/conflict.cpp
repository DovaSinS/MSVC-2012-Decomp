// Resolving a register conflict by spilling one of the two values.
#include "regasg.h"

struct tagBV;
struct tagSBVNEXTPOS { char data[12]; };
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvFree(tagBV *);
tagBV *__fastcall BvAllocPbv(int pool);
Tuple *__fastcall RegFindInDstList(tagSYM *, Tuple *);
Tuple *__fastcall RegFindPseudoUse(tagSYM *, Tuple *, Tuple **);
Tuple *__fastcall MakeRegSet(tagFUNC *);
void __fastcall AppendDst(Tuple *, Tuple *);
void __fastcall RemoveDst(Tuple *, Tuple *);
tagSYM *__fastcall RegAssign(Tuple *, Tuple *);
tagSYM *__fastcall RegGetSubReg(tagSYM *, unsigned, unsigned, unsigned);
void __fastcall RegSpill(unsigned long, Tuple *, Tuple *);

// @ 0x101e3b50 open other: the build differs in stack-slot assignment and in how the bit-vector loop is
// re-entered; the source below follows the original's branches but cannot be made byte-exact here
void __fastcall RegFixConflict(Tuple *t, unsigned long reg)
{
    REGSTATE *st = &tls_0;
    if (!RegFindInDstList(st->regmap[reg], t)) {
        Tuple *found = 0;
        Tuple *use = RegFindPseudoUse(st->regmap[reg], t->next, &found);
        RegSpill(reg, t, use);
        st->regmap[reg] = 0;
        return;
    }
    Tuple *u = *(Tuple **)((char *)t + 0x30);
    for (; u; u = u->next) {
        if (u->kind != 1)
            continue;
        tagSYM *s = (tagSYM *)u->field_28;
        if (s->field_8 != 1)
            continue;
        tagSYM *cls = (tagSYM *)s->field_c;
        if (cls->field_20 == reg)
            break;
    }
    if (!u)
        u = *(Tuple **)((char *)t + 0x34);
    tagBV *bv = BvAllocPbv(9);
    *((unsigned char *)bv + 4) = 9;
    for (Tuple *v = *(Tuple **)((char *)t + 0x30); v; v = v->next) {
        if (v->kind == 1 && ((tagSYM *)v->field_28)->field_8 == 1)
            SbvSetBit(bv, ((tagSYM *)((tagSYM *)v->field_28)->field_c)->field_20);
    }
    for (Tuple *v = *(Tuple **)((char *)t + 0x34); v; v = v->next) {
        if (v->kind == 1 && ((tagSYM *)v->field_28)->field_8 == 1)
            SbvSetBit(bv, ((tagSYM *)((tagSYM *)v->field_28)->field_c)->field_20);
        else if (v->kind == 0xa)
            SbvOr(bv, *(tagBV **)((char *)v + 0x24));
    }
    Tuple *rs = MakeRegSet(*(tagFUNC **)((char *)t + 0x18));
    AppendDst((Tuple *)((char *)t + 0x18), rs);
    Tuple *dst = *(Tuple **)((char *)t + 0x34);
    tagSYM *a = RegAssign(t, dst);
    SbvFree(*(tagBV **)((char *)rs + 0x24));
    RemoveDst((Tuple *)((char *)t + 0x18), rs);
    dst->field_28 = (int)RegGetSubReg(a, 0,
        (*(unsigned short *)((char *)dst + 0x10) & 0xfff) * 8,
        ((tagSYM *)dst->field_24)->field_28 * 8);
    if (u) {
        u->field_28 = (int)RegGetSubReg(a, 0,
            (*(unsigned short *)((char *)u + 0x10) & 0xfff) * 8,
            ((tagSYM *)u->field_24)->field_28 * 8);
    }
    st->regmap[reg] = 0;
}
