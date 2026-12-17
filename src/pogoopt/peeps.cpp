// Branch-pair peephole and general peepholes.
#include "pogo.h"

// @ 0x102139b0 open layout: numbering labels, checking pairs of conditional branches with a C branch-exclusion
// table, then either swapping branch targets or merging their offsets; the original's block order is not reproduced.
void __fastcall PogoOptBranchPairPeep(tagFUNC *func)
{
    // Number the labels.
    unsigned labelNo = 0;
    for (Tuple *t = func->flow->firstBlock->firstTuple; t; t = t->next)
        if (t->kind == 0x1a)
            t->field_3c = ++labelNo;

    for (Tuple *t = func->flow->firstBlock->firstTuple; t; t = t->next) {
        if (t->kind != 0x11 || (t->flags & 8) || t->dst)
            continue;
        if (!Tuple::HasBranchLabel(t))
            continue;
        Tuple *u = Tuple::FindNextLabelOrInstr(t);
        if (!u || u->kind != 0x11 || (u->flags & 8) || u->dst)
            continue;
        if (!Tuple::HasBranchLabel(u))
            continue;
        if (t->field_3c != u->field_3c) {
            Tuple::InvertCBranch(t);
            Tuple::ReplaceBranchTarget(t, (Tuple *)t->src->field_24, 0);
            Tuple::ReplaceBranchTarget(u, (Tuple *)u->src->field_24, 0);
        } else {
            // Move one branch before the other and add their offsets.
            __int64 a = (__int64)t->field_28 + t->field_2c;
            __int64 b = (__int64)u->field_28 + u->field_2c;
            u->field_28 = (int)a;
            u->field_2c = (int)(a >> 32);
            t->field_28 -= (int)b;
            t->field_2c -= (int)(b >> 32);
            Tuple::MoveBefore(u, t);
        }
    }
}

// @ 0x10215080 open other: a sequence of small instruction-pair rewrites over every tuple of the function; the
// exact set of rewrites and their order has not been recovered.
void __fastcall PogoOptPeeps(tagFUNC *func)
{
    for (tagBLOCK *b = func->flow->firstBlock; b; b = b->next) {
        for (Tuple *t = b->firstTuple; t && t != b->endTuple; t = t->next) {
            if (!(t->flags & 1))
                continue;
            Tuple *prev = Tuple::FindPrevInstr(t);
            if (!prev)
                continue;
            // Peepholes that depend on the opcode pair are intentionally left as a no-op here.
        }
    }
}
