#include "impl.h"

// Completely unroll a loop whose trip count is known.  The original walks the
// loop's latch/branch tuples, saves the originals aside and rebuilds a chain of
// copies with renamed induction variables.
// @ 0x10172e90 open other: the copy chain, SSA list walks and frame shape are
// reconstructed but the compiler's register allocation and 549-byte instruction
// stream are not reproduced (ours is 446 bytes with a smaller frame).
void __fastcall LurCompletelyUnrollLoop(tagLOOP *loop, __int64 n)
{
    LurTls *st = &tls_0;
    Tuple *inner = *(Tuple **)((char *)loop->latch + 0x20);
    Tuple *base = *(Tuple **)((char *)inner + 0x18);
    Tuple *t = *(Tuple **)((char *)base + 0x18);
    Tuple *save10 = *(Tuple **)((char *)t + 0x18);
    unsigned char cv = *(unsigned char *)((char *)t + 0xf) & 0x1f;

    if (LurMultipleExits(loop))
        return;
    LurDeriveExitLabel(loop);

    int countLow = (int)n;
    int countHigh = (int)(n >> 32);

    if (st->field_efa8 && countHigh >= 0 && (countHigh > 0 || countLow > 1))
        LurRemoveIvStride(loop);

    Tuple *branch = *(Tuple **)((char *)save10 + 0x18);
    if (st->field_1073c != 2) {
        RemoveBranch(base);
        Remove(save10);
    }

    Tuple *origSrc = *(Tuple **)((char *)branch + 4);
    *(unsigned *)((char *)branch + 4) = 0;
    Tuple *hdr = *(Tuple **)((char *)loop + 0x14);
    Tuple *copy1 = CopyUniqueList(*(Tuple **)((char *)hdr + 0x1c), 0);
    LurTieDupToOriginal(copy1, *(Tuple **)((char *)hdr + 0x1c));
    LurRenameIvs(loop, 0);
    save10 = 0;

    Tuple *bottom = 0;
    if (countHigh > 0 || (countHigh == 0 && countLow > 0)) {
        *(unsigned *)((char *)branch + 4) = 0;
        Tuple *copy2 = CopyUniqueList(*(Tuple **)((char *)hdr + 0x1c), 0);
        LurTieDupToOriginal(copy2, *(Tuple **)((char *)hdr + 0x1c));

        if (st->field_efa8 && countHigh >= 0 && (countHigh > 0 || countLow > 1)) {
            LurRenameIvs(loop, 1);
            LurModifyInterf(loop, copy2, (int)copy1);
            LurRemoveExtraPrefetches(loop, -1, 0);
            bottom = LurDeriveBottomOfCopy(copy2);
            *(void **)((char *)copy2 + 4) = *(void **)((char *)branch + 4);
            *(void **)((char *)branch + 4) = bottom;
            *(void **)((char *)bottom + 0x18) = branch;
            ++save10;
        }
    }

    if (st->field_efa8 && countHigh >= 0 && (countHigh > 0 || countLow > 1)) {
        LurCalculateFinalValues(loop, *(int *)((char *)branch + 4), cv);
        LurRenameIvs(loop, 0);
    }

    *(void **)((char *)branch + 4) = origSrc;
    Tuple *after = *(Tuple **)((char *)loop + 8);
    if (!after)
        return;
    Tuple *owner = *(Tuple **)((char *)loop + 0x14);
    if (*(void **)owner == (void *)loop) {
        *(void **)((char *)after + 4) = loop;
        return;
    }
    Tuple *p = *(Tuple **)((char *)after + 4);
    if ((void *)p == (void *)loop) {
        *(void **)((char *)p + 4) = loop;
    } else {
        while (p && *(void **)p != (void *)loop)
            p = *(Tuple **)p;
        if (p)
            *(void **)p = loop;
    }
}
