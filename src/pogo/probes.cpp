#include "fleet/pogo_s021.h"

// Record where a multi-probe's assignments were placed.
// @ 0x10205830 open regalloc: the original keeps arg 3 in ecx and arg 4 in esi, the build swaps them
void __fastcall PogoPlaceMultiProbeAssignments(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *chosen;
    if (a == b) {
        if (((PogoProbeData *)c->field_28)->field_4 == 0xe)
            chosen = a;
        else
            chosen = c;
    } else {
        chosen = b;
    }
    ((PogoProbeData *)c->field_28)->field_1c = chosen;
    ((PogoProbeData *)c->field_28)->field_20 =
        ((PogoProbeData *)b->field_28)->field_28;
}
