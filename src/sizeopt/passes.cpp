// Other late sizeoptimisation peepholes. Each still differs from the original.
#include "fleet/tuple_s012.h"

struct SzoOpnd {
    int field_0, field_4, field_8, field_c, field_10, field_14;
    unsigned char byte_8, byte_9, byte_18;
};

extern unsigned char __fastcall EquivType(TupleType *a, TupleType *b);
extern void __fastcall SymMakeEquiv(Tuple *a, Tuple *b, Tuple *c, unsigned n);
extern Tuple *__fastcall Copy(Tuple *t);
extern int __fastcall SzoFindHighZero(Tuple *t);
extern int __fastcall SzoLeafHiZero(Tuple *t);
extern int __fastcall SzoLeafChangeable(Tuple *t, int n);
extern int __fastcall SzoInstrChangeable(Tuple *t, int n);
extern int __fastcall SmdOpcodeIsShift(Tuple *t);
extern void __fastcall UnlinkDst(Tuple *a, Tuple *b);
extern void __fastcall Remove(Tuple *t);
extern void __fastcall ReplaceDst(Tuple *a, Tuple *b);
extern void __fastcall SymSetSyDef(Tuple *a, Tuple *b);
extern void __fastcall MapOpcode(Tuple *t, unsigned code);
extern void __fastcall SzoResetLeafHiZero(Tuple *t);
extern int __fastcall SzoReplace(Tuple *a, Tuple *b, Tuple *c, Tuple *(__fastcall *d)(Tuple *, Tuple *, Tuple *));
extern int __fastcall SmdCanResizeReg(Tuple *t, int n);

extern void __fastcall SzoResizeInstr(Tuple *t, int n);
extern Tuple *__fastcall sub_10142170(Tuple *a, Tuple *b, TupleType type, int n);
extern void __fastcall Init(TupleType *out, unsigned a, unsigned b, unsigned c);
extern __int64 __fastcall FixIval(__int64 v, __int64 *p, TupleType ty);
extern tagSYM *__fastcall RegGetSubReg(tagSYM *s, unsigned a, unsigned b, unsigned c);
extern int g_103f337c;

struct tagBLOCK { Tuple *first, *last; };

struct SzoFn { int unused; };

Tuple *__fastcall sub_101ad9e0(Tuple *t, Tuple *other, TupleType type, int n);

// @ 0x101422a0 open other: 176 bytes with a cold piece; rewrites a convert leaf through SzoFindHighZero
int __fastcall SzoUnnecessaryConvert(Tuple *t)
{
    Tuple *src = t->src;
    if (!src || !(1 << src->kind & 6))
        return 0;
    if (((SzoOpnd *)src->field_24)->field_0)
        return 0;
    int shift = ((src->type.bits & 0xfff) - (t->type.bits & 0xfff)) * 8;
    if ((src->type.bits & 0x1f000) == 0x2000)
        ++shift;
    return SzoFindHighZero((Tuple *)src->field_24) > shift;
}

int __fastcall SzoInstrSrc1HiGarb(Tuple *t);

int __fastcall SzoReplace(Tuple *t, Tuple *a, Tuple *b, Tuple *(__fastcall *f)(Tuple *, Tuple *, Tuple *));

// @ 0x10142070 open other: 255 bytes; Init/SzoRetypeLeaf/SzoResetLeafHiZero sequence
void __fastcall SzoResizeInstr(Tuple *t, int n)
{
    TupleType type;
    Init(&type, (t->type.bits >> 12) & 0x1f, n, 0);
    t->type = type;
    Tuple *dst = t->dst;
    if (dst->type.bits == g_103f337c)
        return;
    TupleType t2;
    Init(&t2, (type.bits >> 12) & 0x1f, n, 0);
    sub_10142170(dst, dst, t2, 0);
    SzoResetLeafHiZero(dst);
    if (((SzoOpnd *)dst->field_24)->field_0 && (dst->kind != 0x0b) && !(dst->field_14 & 0x80)) {
        if ((t->type.bits & 0xfff) != n) {
            TupleType t3;
            Init(&t3, (type.bits >> 12) & 0x1f, n, 0);
            sub_10142170(dst, dst, t3, 0);
        }
    }
}

// @ 0x10142170 open type: cl 17 mangles the by-value TupleType parameter with an extra hidden argument, so this definition cannot carry the public name; named by address instead
Tuple *__fastcall sub_10142170(Tuple *t, Tuple *other, TupleType type, int n)
{
    if (t->type.bits == type.bits)
        return t;
    int w = type.bits & 0xfff;
    if (t->kind <= 2) {
        if (!(((SzoOpnd *)t->field_24)->byte_9 & 0x20)) {
            SymMakeEquiv((Tuple *)t->field_24, other, (Tuple *)&type, n);
            if (n && t->kind == 1 && t->field_28 && ((SzoOpnd *)t->field_28)->byte_8 == 1)
                t->field_28 = (int)RegGetSubReg((tagSYM *)((SzoOpnd *)t->field_24)->field_c, w, 8, 8);
        } else {
            ((SzoOpnd *)((SzoOpnd *)t->field_24)->field_c)->byte_9 |= 0x20;
            t->field_38 += n;
        }
        t->type = type;
        return t;
    }
    if (t->kind <= 6) {
        __int64 v = *(const __int64 *)&t->field_28;
        v = FixIval(v, &v, type);
        t->field_2c = (int)v;
    }
    t->type = type;
    return t;
}

int __fastcall SzoInstrHiZero(Tuple *t);

void __fastcall SzoShortenToWord(tagBLOCK *b);

int __fastcall SzoRemoveOpImp(Tuple *t, int n, TupleType *ty);

int __fastcall SzoLeafChangeable(Tuple *t, int n);

int __fastcall SzoInstrChangeable(Tuple *t, int n);
