// Component-arc operations: adjust the weight of an arc between two components.
#include "pogolayout.h"


// Find the arc between two components in the anchored component's list.
static tagCOMPARC *FindArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, tagCOMPARC **prev_out)
{
    tagCOMPARC *a = comp->arcs;
    tagCOMPARC *prev = 0;
    while (a) {
        if (a->comp[0] == comp) {
            if (a->comp[1] == other)
                break;
            a = a->next[0];
        } else {
            if (a->comp[0] == other)
                break;
            a = a->next[1];
        }
        prev = a;
    }
    *prev_out = prev;
    return a;
}

// @ 0x10212120 open frame: the original aligns esp to 8 and saves esi; the build uses a plain frame
void __fastcall PogoLayoutAddComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount)
{
    __int64 delta = amount;                         // aligned for the 64-bit argument
    tagPOGOCOMP *first = comp;
    tagCOMPARC *a = comp->arcs;
    while (a) {
        tagPOGOCOMP *peer = (a->comp[0] == first) ? a->comp[1] : a->comp[0];
        if (peer == other)
            break;
        a = (a->comp[0] == first) ? a->next[0] : a->next[1];
    }
    if (a) {
        *(__int64 *)&a->weight_lo += delta;
        PogoLayoutUnlinkArc(a);
    } else {
        tagCOMPARC *n = PogoLayoutAllocArc(first, other, delta);
        PogoLayoutInsertArc(n);
    }
}
