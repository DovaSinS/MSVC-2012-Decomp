// Profile-guided loop unrolling: guarding and peeling a loop.
#include "pogolur.h"

// @ 0x10213500 open regalloc: the original keeps the loop in ebx and the operand in esi; the build saves edi first
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *tuple)
{
    if (count) {
        tls_108a0 = count;
        tls_1089c = (__int64 *)loop->inner14->inner1c->tuple->value;
        PogoPlaceLoopScaleProbes(loop);
        return;
    }
    if (!tuple) {
        *tls_1089c += (__int64)tls_108a0 * -100000000;
        PogoPlaceLoopScaleProbes(loop);
        return;
    }
    __int64 step = *tls_1089c / 100000000;
    __int64 scaled = tls_108a0 / step;
    tagPROBELABELINFO *label = PogoSetLabelInfo(tuple, scaled * 100000000);
    *tls_1089c -= (__int64)tls_108a0 * label->value;
    Tuple *inner = (Tuple *)loop->inner14->inner1c;
    tagPROBEINFO *probe = PogoSetBranchInfo(tuple, PBT_3, 0);
    tagLOOP *tl = (tagLOOP *)((char *)loop + 0xc);
    probe->probFlag = 0;
    (void)inner;
    (void)tl;
    PogoLurUpdateLoopBranch(tuple);
    PogoLurUpdateLoopBranch(loop->inner14->inner1c->tuple);
}
