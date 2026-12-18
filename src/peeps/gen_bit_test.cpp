// Turning a compare-and-branch pair into a bit test.
#include "peeps.h"

struct BitUse {
    char pad_0[0x8];
    int field_8;
};

// @ 0x10080fb0 open layout: the original moves a rare tail block into the cold area and threads the use list through
// shared exits; the plain build keeps a different block order and different scratch registers.
int __fastcall PpGenBitTest(Tuple *t, Tuple **out)
{
    Tuple *dst = (Tuple *)t->dst;
    Tuple *use = (Tuple *)FindUseSym(dst->sym, 0);
    if (!use)
        return 0;
    unsigned char cc = CCPTupCondcode(use);
    if (cc != 1 && cc != 2)
        return 0;

    Tuple *src = (Tuple *)t->src;
    if (src->kind != 1)
        return 0;
    Tuple *after = src->next;
    if (!after || after->kind != 7 || (after->field_28 | after->field_2c))
        return 0;
    if (!((1u << src->kind) & 6) || (src->type.bits & 0xfff) == 1)
        return 0;

    tagSYM *s = (tagSYM *)src->sym;
    if (!s || s->field_40 != 2)
        return 0;
    if (s->field_28 < 0 || s->field_2c < 0)
        return 0;

    Tuple *def = (Tuple *)FindDef(t, dst, 0);
    if (!def || def->opcode != 0xa)
        return 0;
    Tuple *defsrc = (Tuple *)def->src;
    if (!defsrc || !defsrc->next || defsrc->next->kind == 7)
        return 0;
    if (tls_dcf4 || FWvmSafe)
        return 0;

    int shift = 0;
    if (!PpIs1ShiftLeft(def, &shift, defsrc, 0, 0, 0) &&
        !PpIs1ShiftLeft(def, &shift, defsrc->next, 0, 0, 0))
        return 0;

    Tuple *tmp = (Tuple *)LoMakeTmpVarReg(src->type);
    ((tagSYM *)tmp->sym)->field_44 = 1;
    ((tagSYM *)tmp->sym)->field_40 = 1;

    CCPChangeCC(use, 0xa);
    t->opcode = (int)MapOpcode(0x12);
    Tuple *test = (Tuple *)MakeUnary(0x160, src->type, tmp, (Tuple *)1, Tuple::InsertAfter, t);
    if (ReadsVolatile(test))
        test = (Tuple *)Volatilize(test, 0);
    ((tagSYM *)tmp->sym)->field_38 = test;
    ((tagSYM *)tmp->sym)->field_3c = (tagSYM *)t;
    ReplaceSrcMemOpt(t, t->src, test, 0);
    ReplaceSrc(t, t->src, tmp, 0);
    if (out)
        *out = tmp;
    return 1;
}
