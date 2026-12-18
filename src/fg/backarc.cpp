// Finding back arcs in the flow graph.
#include "flowblocks.h"

// @ 0x1018a1f0 forced 0,1,2,3,5,6,7,8,4
tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *b)
{
    tagBLOCK *result = nullptr;
    for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut) {
        tagBLOCK *d = arc->destination;
        if (d->number > b->number)
            continue;
        if (result && d->number >= result->number)
            continue;
        result = d;
    }
    return result;
}
