#include "impl.h"

// Insert the code that computes a loop's trip count before the loop.  The
// original builds a temporary register of a suitable width, compares the loop's
// bound and induction variables, and then emits a chain of LurGenBinary tuples
// (subtract, multiply, compare) plus a conditional branch.  Rare width cases
// live in a cold block.
// @ 0x10173320 open other: the tuple-construction sequence and its cold blocks
// are reconstructed but the compiler's ordering and register allocation for
// the many temporaries are not reproduced byte for byte.
Tuple *__fastcall LurInsertTripCountCode(tagLOOP *loop, tagBLOCK *block)
{
    LurTls *st = &tls_0;
    Tuple *ivInfo = *(Tuple **)((char *)loop + 0x18);
    Tuple *tuple = *(Tuple **)((char *)*(Tuple **)((char *)ivInfo + 0x20) + 0x18);
    Tuple *cmp = *(Tuple **)((char *)loop + 0x38);
    Tuple *lhs = *(Tuple **)((char *)loop + 0x40);
    Tuple *rhs = *(Tuple **)((char *)loop + 0x44);

    unsigned width = *(unsigned short *)((char *)rhs + 0x10) & 0xfff;
    int w = width == 4 ? 4 : (width == 8 ? 8 : 4);
    int out = 0;
    TupleType ty = Init(&out, w, 1);
    Tuple *reg = Tuple::MakeTmpReg(ty);

    Tuple *bl = *(Tuple **)((char *)block + 0x20);
    Tuple *a = *(Tuple **)((char *)bl + 0x18);
    Tuple *b = *(Tuple **)((char *)a + 0x18);
    if (Tuple::CmpLeafs(b, *(Tuple **)((char *)loop + 0x48))) {
        w = 6; width = 4; out = 3;
        ty = Init(&out, w, 1);
        reg = Tuple::MakeTmpReg(ty);
    }

    unsigned char k5 = 5, k3 = 3, k6 = 6, k4 = 4;
    Tuple *lhsType = *(Tuple **)((char *)lhs + 0x10);
    Tuple *rhsType = *(Tuple **)((char *)rhs + 0x10);
    (void)lhsType; (void)rhsType;

    if (st->field_10734 == 2) {
        // Cold: copy the bound tuple's constant payload into fresh storage.
        Tuple *payload = *(Tuple **)((char *)rhs + 0x28);
        void *mem = getmem(0x50);
        *(void **)((char *)tuple + 0x28) = mem;
        for (int i = 0; i < 0x14; ++i)
            ((int *)mem)[i] = ((int *)payload)[i];
    }

    if (TupleType::EquivType(*(TupleType *)((char *)cmp + 0x10), *(TupleType *)&ty)) {
        Tuple *cvt = Tuple::MakeTmpUnary(0x514, ty, rhs, Tuple::InsertBefore, tuple);
        rhs = cvt->dst;
    }
    if (TupleType::EquivType(*(TupleType *)((char *)lhs + 0x10), *(TupleType *)&ty)) {
        Tuple *cvt = Tuple::MakeTmpUnary(0x514, ty, lhs, Tuple::InsertBefore, tuple);
        lhs = cvt->dst;
    }

    unsigned char kind = *(unsigned char *)((char *)tuple + 0xf) & 0x1f;
    int dup = LurNeedDuplicateZeroTripTest(loop, k5, k3, k6, k4, kind);
    Tuple *result = 0;

    if (dup) {
        Tuple *cmp2 = Tuple::MakeTmpCompare(ty, rhs, lhs, Tuple::InsertBefore,
                                            *(Tuple **)((char *)tuple + 0x30));
        Tuple *br = Tuple::MakeBranch(0x53d, *(unsigned char *)((char *)tuple + 0xf) & 0x1f,
                                      rhs, cmp2->dst, *(Tuple **)((char *)cmp2 + 0x24),
                                      Tuple::InsertBefore, (Tuple *)block);
        result = br;
    } else if (kind == k5) {
        result = LurGenBinary(0x534, lhs, rhs, reg);
    } else if (kind == k3) {
        __int64 bound = *(__int64 *)((char *)rhs + 0x28);
        Tuple *konst = Tuple::MakeIntConst(ty, -bound);
        result = LurGenBinary(0x52c, LurGenBinary(0x52d, lhs, rhs, reg), konst, reg);
    } else if (kind == k6) {
        __int64 bound = *(__int64 *)((char *)rhs + 0x28);
        Tuple *konst = Tuple::MakeIntConst(ty, -bound);
        tuple = LurGenBinary(0x52d, lhs, rhs, reg);
        result = LurGenBinary(0x52c, tuple, konst, reg);
    } else if ((unsigned char)kind == k4) {
        tuple = LurGenBinary(0x52d, lhs, rhs, reg);
        result = LurGenBinary(0x52c, tuple, rhs, reg);
    }
    return result;
}
