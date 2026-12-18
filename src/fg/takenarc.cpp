// Whether an arc is the taken one in a block.
#include "fleet/tuple_s012.h"

struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    int field_c;
};

struct tagBLOCK {
    int field_0;
    int field_4;
    int field_8;
    tagARC *field_c;
};

// @ 0x101c1fe0 exact
int __fastcall FgIsTakenArc(tagARC *arc, tagBLOCK *block)
{
    tagARC *first = block->field_c;
    tagARC *next = first->next;
    if (next->field_c != block->field_0)
        first = next;
    return arc == first;
}
