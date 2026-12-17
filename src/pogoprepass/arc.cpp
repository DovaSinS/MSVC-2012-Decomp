// Adding an arc to a block's list.
#include "pool.h"

struct PogoPrepArc {
    PogoPrepArc *next;
    char field_4[8];
    int value;
};

struct tagBLOCK {
    char field_0[0xc];
    PogoPrepArc *arcs;
};

// @ 0x10217560 exact
void __fastcall PogoPrepAddArcToList(tagBLOCK *block, int value)
{
    PogoPrepArc *arc = (PogoPrepArc *)getmem(8, 0x38);
    arc->value = value;
    arc->next = block->arcs;
    block->arcs = arc;
}
