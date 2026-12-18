// Combining store regions into a lifetime's list.
#include "fleet/ncolor_s003.h"

struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    tagNCOLREGION *regions;                         // 0x8
};

// A region in a lifetime's list.
struct StoreRegion {
    StoreRegion *next;                              // 0x0
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    NCOLUSE *uses;                                  // 0x18
};

// @ 0x10221590 open regalloc: the original keeps life in edx, the position in ebx and the previous region in ecx; the build keeps them in edx/ecx/edi
void NColCombineStoreRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region, unsigned position)
{
    StoreRegion *r = (StoreRegion *)life->regions;
    StoreRegion *prev = 0;
    while (r) {
        if (!r->field_14 && r->uses->position == position && !r->uses->next)
            break;
        prev = r;
        r = r->next;
    }
    if (!r)
        return;
    if (prev)
        prev->next = r->next;
    else
        life->regions = (tagNCOLREGION *)r->next;
    NCOLUSE *uses = ((StoreRegion *)region)->uses;
    NCOLUSE *up = 0;
    for (;;) {
        if (uses->position > position)
            break;
        up = uses;
        uses = uses->next;
        if (!uses)
            break;
    }
    if (up) {
        r->uses->next = up->next;
        up->next = r->uses;
    } else {
        r->uses->next = ((StoreRegion *)region)->uses;
        ((StoreRegion *)region)->uses = r->uses;
    }
}
