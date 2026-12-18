// Keeping a region's list of tup ranges sorted by its first tup.
#include "pool.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    char field_4[4];
    unsigned start;                                 // 0x8: first tup
    unsigned end;                                   // 0xc: last tup, inclusive
};

struct tagNCOLREGION {
    char field_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
};

// @ 0x100c9b70 forced 0,2,3,4,5,6,1
void NColInsertTupRegion(tagNCOLREGION *region, unsigned start, unsigned end)
{
    tagNCOLTUPRGN *item = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
    item->start = start;
    item->end = end;
    tagNCOLTUPRGN *cur = region->ranges;
    if (cur->start > end) {
        item->next = cur;
        region->ranges = item;
        return;
    }
    tagNCOLTUPRGN *prev = 0;
    while (cur && cur->start <= end) {
        prev = cur;
        cur = cur->next;
    }
    item->next = cur;
    prev->next = item;
}
