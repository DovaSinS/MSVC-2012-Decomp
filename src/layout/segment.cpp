// Combining segments of the layout graph.
#include "layout.h"

const char g_1003ca00[] = "LayoutCombineSegment";
tagLOGGRAPH *g_103fa228;

// @ 0x10212d90 open regalloc: the original keeps a in esi, an in edi and bn in ebx; this build leaves a in ecx and uses only esi/edi
void LayoutCombineSegment(tagLOGNODE *a, tagLOGNODE *b)
{
    tagLOGNODE *bn = b->field_28;
    tagLOGNODE *an = a->field_28;
    if (a != a->component)
        assert(g_1003ca00, 0x45);
    if (b != b->component)
        assert(g_1003ca00, 0x46);
    if (!an || !bn)
        assert(g_1003ca00, 0x47);
    int sum = an->field_3c + an->field_38;
    b->field_3c = sum;
    sum += b->field_38;
    b->component = a;
    tagLOGNODE *next = b->field_20;
    if (!next) {
        a->field_20 = b;
        a->field_28 = bn;
        b->field_28 = next;
    }
    g_103fa228->node_count--;
}
