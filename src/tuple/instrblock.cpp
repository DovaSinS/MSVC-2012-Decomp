#include "flowblocks.h"

// @ 0x1015f850 exact
tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// @ 0x1017c9c0 forced 0,6,1,3,4,5,2,7; reg current esi
void Tuple::SetInstrBlockInRange(Tuple *first, Tuple *last)
{
    tagBLOCK *current = 0;
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (t->kind == KIND_BLOCK)
            current = (tagBLOCK *)t->field_28;
        if (t->flags & TUPLE_IS_INSTR)
            t->field_2c = (int)current;
    }
}

// @ 0x1017c9a0 exact
void Tuple::SetInstrBlock(tagFUNC *func)
{
    tagFLOWGRAPH *graph = func->graph;
    SetInstrBlockInRange(graph->first->marker, graph->last->last);
}
