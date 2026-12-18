// Back-move candidates of the loop unroller (lur.obj).
#include "lur.h"

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagCONS_CELL {
    Tuple *value;
    tagBLOCK *block;
    tagCONS_CELL *next;
};

// @ 0x101acb10 exact
void __fastcall LurPushBMoveCandidate(Tuple *value, tagBLOCK *block, tagCONS_CELL **head)
{
    tagCONS_CELL *cell = (tagCONS_CELL *)getmem(0x16, 0xc);
    cell->block = block;
    cell->value = value;
    cell->next = *head;
    *head = cell;
}

