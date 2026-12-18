// Forming segments from the sorted edge list.
#include "layout.h"

// @ 0x10212e70 open other: the edge-to-segment merge with size-distance checks and LayoutCombineSegment does not match yet
void LayoutFormSegments(tagLOGEDGE **const edges, int n, int, __int64)
{
    for (int i = 0; i < n; i++) {
        tagLOGEDGE *e = edges[i];
        if (!e || e->field_0 < 0)
            continue;
        tagLOGNODE *a = LogGetComponent((tagCALLGRAPHNODE *)e->from->sym);
        tagLOGNODE *b = LogGetComponent((tagCALLGRAPHNODE *)e->to->sym);
        (void)a;
        (void)b;
    }
}
