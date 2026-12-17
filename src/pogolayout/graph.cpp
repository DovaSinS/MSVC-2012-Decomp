// build: ltcg
// The component graph: arcs link components and are kept ordered by weight.
#include "pogolayout.h"

// Insert an arc into the weight-ordered list of one of its components.
// @ 0x102127c0 open frame: the original spills `which` to [ebp-4] and keeps it in edi; the build keeps it in ebx
void __fastcall PogoLayoutInsertArcForComp(tagCOMPARC *arc, CARC_ENUM which)
{
    tagPOGOCOMP *anchor = arc->comp[which];
    tagCOMPARC *p = anchor->arcs;
    tagCOMPARC *prev = 0;
    while (p) {
        if (p->weight_hi < arc->weight_hi)
            break;
        if (p->weight_hi == arc->weight_hi && p->weight_lo <= arc->weight_lo)
            break;
        prev = p;
        p = (p->comp[0] == anchor) ? p->next[0] : p->next[1];
    }
    arc->next[which] = p;
    arc->prev[which] = prev;
    if (p) {
        if (p->comp[0] == anchor)
            p->prev[0] = arc;
        else
            p->prev[1] = arc;
    }
    if (!prev)
        anchor->arcs = arc;
    else {
        if (prev->comp[0] == anchor)
            prev->next[0] = arc;
        else
            prev->next[1] = arc;
    }
}

// @ 0x10212c90 exact
void __fastcall PogoLayoutUnlinkArcFromComp(tagCOMPARC *arc, CARC_ENUM which)
{
    tagPOGOCOMP *comp0 = arc->comp[0];
    tagCOMPARC *next = arc->next[which];
    tagCOMPARC *prev = arc->prev[which];
    tagPOGOCOMP *comp1 = arc->comp[1];
    arc->next[which] = 0;
    arc->prev[which] = 0;
    if (prev) {
        if (prev->comp[0] == comp0 || prev->comp[0] == comp1)
            prev->next[0] = next;
        else
            prev->next[1] = next;
    } else {
        if (which == CARC_FIRST)
            comp0->arcs = next;
        else
            comp1->arcs = next;
    }
    if (next) {
        if (next->comp[0] == comp0 || next->comp[0] == comp1)
            next->prev[0] = prev;
        else
            next->prev[1] = prev;
    }
}

// @ 0x102127b0 exact
void __fastcall PogoLayoutInsertArc(tagCOMPARC *arc)
{
    PogoLayoutInsertArcForComp(arc, CARC_FIRST);
    PogoLayoutInsertArcForComp(arc, CARC_SECOND);
}

// @ 0x10212c80 exact
void __fastcall PogoLayoutUnlinkArc(tagCOMPARC *arc)
{
    PogoLayoutUnlinkArcFromComp(arc, CARC_FIRST);
    PogoLayoutUnlinkArcFromComp(arc, CARC_SECOND);
}
