// Profile-guided loop unrolling: scaling a fixed-trip-count loop.
// build: /Oy
#include "pogolur.h"

// @ 0x10213640 open regalloc: the original saves ecx and uses ebx for the loop; the build makes a frame pointer or uses ebp
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused)
{
    PogoInner1c *inner = loop->inner14->inner1c;
    if (count) {
        __int64 *value = inner->tuple->value;
        tls_10898 = value;
        *tls_10898 /= count;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        PogoLurUpdateLoopBranch(inner->tuple);
    }
    tls_10898 = 0;
}
