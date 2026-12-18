#include "impl.h"

enum SR_Action { SR_None = 0, SR_Add = 1, SR_Rotate = 2 };

// Build the strengthened initial value for an induction variable: widen the
// value at the insertion point and, when the type is compatible, insert a
// rotate/intrinsic chain.  The original emits a cold path for narrow types.
// @ 0x1019b930 open other: the SSA temporaries, Make* call sequence and cold
// block placement are not reproduced byte for byte.
Tuple *__fastcall LurStrengthReduceInitialValue(tagLOOP *loop, Tuple *t, Tuple *u,
                                                tagBLOCK *block, TupleType type, SR_Action action)
{
    (void)loop; (void)action;
    LurTls *st = &tls_0;

    *(unsigned *)((char *)t + 0x1c) &= ~0x40u;
    Tuple *point = LurFindIvWidenInsertionPoint(block);
    *(unsigned *)((char *)st + 0xf2dc) = 0;
    SbvSetBit((tagBV *)&st->field_f5a4, (unsigned long)t->field_14 >> 2);
    Tuple *result = 0;

    unsigned base = (type.bits >> 12) & 0x1f;
    if (base == 6 || base == 7) {
        // Cold path: an equivalent symbol and a MakeSym tuple.
        unsigned short low = (unsigned short)t->type.bits & 0xfff;
        int w = 0;
        TupleType initTy = Init(&w, type.bits, low);
        tagSYM *equiv = SymMakeEquiv(0, initTy, 1, 0);
        unsigned char k = *(unsigned char *)((char *)equiv + 8);
        unsigned op = (k == 3 || k == 4 || k == 5 || k == 6) ? 0x4fc : 0x4fd;
        result = Tuple::MakeSym(op, type, equiv);
        (void)point;
        return result;
    }

    Tuple *ival = Tuple::MakeUnary(0x514, type, t, 0, Tuple::InsertAfter, 0);
    *(void **)((char *)ival->block + 0x18) = t;
    ival->field_14 &= ~3;
    ival->field_2c = u->field_2c;

    Tuple *konst = Tuple::MakeIntConst(type, 1);
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, konst, Tuple::InsertAfter, 0);
    tmp->field_2c = u->field_2c;
    ++st->field_114dc;
    tmp->set_ssa_DefNo(st->field_114dc);
    Tuple *td = tmp->dst;
    td->field_14 = (td->field_14 & ~1) | 2;
    *(void **)((char *)td + 0x18) = tmp;

    TupleType gt;
    if (gt.IsCompatibleWith(type)) {
        Tuple *cvt = Tuple::MakeTmpUnary(0x50d, type, 0, Tuple::InsertAfter, 0);
        cvt->field_2c = u->field_2c;
        *(void **)((char *)cvt->block + 0x18) = u;
        cvt->field_14 &= ~3;
        ++st->field_114dc;
        cvt->set_ssa_DefNo(st->field_114dc);
        Tuple *cd = cvt->dst;
        cd->field_14 = (cd->field_14 & ~1) | 2;
        *(void **)((char *)cd + 0x18) = cvt;

        unsigned short rot = LurGetRotateOpcode((int)(type.bits & 0xfff));
        Tuple *intr = Tuple::MakeIntrinsic(0, type, cvt, tmp, 0, 0, 0, 0, rot);
        *(void **)((char *)intr->block + 0x18) = intr->dst;
        intr->field_14 &= ~3;
        result = intr;
    } else {
        Tuple *cvt2 = Tuple::MakeTmpUnary(0x514, type, 0, Tuple::InsertBefore, 0);
        cvt2->field_2c = u->field_2c;
        *(void **)((char *)cvt2->block + 0x18) = u;
        cvt2->field_14 &= ~3;
        ++st->field_114dc;
        cvt2->set_ssa_DefNo(st->field_114dc);
        Tuple *cd2 = cvt2->dst;
        cd2->field_14 = (cd2->field_14 & ~1) | 2;
        *(void **)((char *)cd2 + 0x18) = cvt2;
        result = cvt2;
    }
    (void)point;
    return result;
}
