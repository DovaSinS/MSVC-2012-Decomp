// Adding a weighted call edge to the block-layout graph.
#include "layout.h"

// @ 0x10212cf0 open frame: the original aligns esp to 8 and saves a node in an outgoing-argument slot; ours uses a locals slot
void LayoutAddEdge(tagSYMBOL *from, tagSYMBOL *to, __int64 weight, int unused)
{
    int lo = (int)weight;
    int hi = *((int *)&weight + 1);
    if ((lo | hi) == 0 || from == to)
        return;
    tagFUNC *fa = from->fn;
    if (fa->field_fe & 1)
        return;
    if (fa->inv && fa->inv->field_68 == -1)
        return;
    tagFUNC *fb = to->fn;
    if (fb->field_fe & 1)
        return;
    if (fb->inv && fb->inv->field_68 == -1)
        return;
    tagLOGNODE *a = LogGetComponent((tagCALLGRAPHNODE *)fa);
    tagLOGNODE *b = LogGetComponent((tagCALLGRAPHNODE *)fb);
    if (weight >= 0)
        LogAddComponentEdge(a, b, weight);
    else
        LogSubComponentEdge(a, b, -weight);
}
