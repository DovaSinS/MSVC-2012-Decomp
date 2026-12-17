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

// @ 0x10212c10 open regalloc: the original keeps `comp` in eax; the build uses esi for the arc walk
void __fastcall PogoLayoutSubComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount)
{
    tagCOMPARC *a = comp->arcs;
    tagCOMPARC *prev = 0;
    while (a) {
        tagPOGOCOMP *peer = (a->comp[0] == comp) ? a->comp[1] : a->comp[0];
        if (peer == other)
            break;
        prev = a;
        a = (a->comp[0] == comp) ? a->next[0] : a->next[1];
    }
    if (!a)
        return;
    int lo = a->weight_lo, hi = a->weight_hi;
    int sublo = *(int *)&amount, subhi = *((int *)&amount + 1);
    if (hi > subhi || (hi == subhi && (unsigned)lo >= (unsigned)sublo)) {
        lo -= sublo;
        hi -= subhi;
        a->weight_lo = lo;
        a->weight_hi = hi;
    } else {
        a->weight_lo = 0;
        a->weight_hi = 0;
    }
    PogoLayoutUnlinkArc(a);
    if ((a->weight_lo | a->weight_hi) == 0)
        PogoLayoutFreeArc(a);
    else
        PogoLayoutInsertArc(a);
}
