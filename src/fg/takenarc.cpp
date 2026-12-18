// Whether an arc is the taken one in a block.
#include "fleet/tuple_s012.h"

struct tagARC {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
};

struct ArcList {
    tagARC *arc;
};

struct tagBLOCK {
    int field_0;
    int field_4;
    int field_8;
    ArcList *list_c;
};

// @ 0x101c1fe0 open regalloc: the build uses eax/esi for the arc chain; the original uses esi/edi
int __fastcall FgIsTakenArc(tagARC *a, tagBLOCK *b)
{
    tagARC *arc = b->list_c->arc;
    int v = arc->field_c;
    if (v == b->field_0)
        return a == arc;
    return 0;
}
