// build: ltcg
// Whether a hot zone is problematic.
#include "fleet/ncolor_internal_s003.h"

// A hot zone: the chain at 0 is the zone's parent, the one at 0xc the zone it is linked to.
struct tagHOTZONE {
    tagHOTZONE *parent;                             // 0x0
    char pad_4[0x8];
    tagHOTZONE *field_c;                            // 0xc
    tagHOTZONE **field_10;                          // 0x10
    void *field_14;                                 // 0x14
    char pad_18[0x8];
    int field_20;                                   // 0x20
};

// An entry of the list at zone+0x14. Its first field points to a link whose 0xc holds a zone.
struct ZoneListEntry {
    void *link;                                     // 0x0
    ZoneListEntry *next;                            // 0x4
};

struct ZoneLink {
    char pad_0[0xc];
    tagHOTZONE *zone;                               // 0xc
};

int NColHotZoneIsParent(tagHOTZONE *photz, tagHOTZONE *photzWalk)
{
    for (; photzWalk; photzWalk = photzWalk->parent)
        if (photz == photzWalk)
            return 1;
    return 0;
}

// @ 0x10082120 forced 0,2,4,5,9,6,7,8,10,11,13,14,15,16,12,1,3
int NColZoneIsProblematic(tagHOTZONE *zone)
{
    if (zone->field_20)
        return 1;
    ZoneListEntry *entry = (ZoneListEntry *)zone->field_14;
    if (!entry)
        return 1;
    tagHOTZONE *target = *zone->field_10;
    while (entry) {
        tagHOTZONE *z = ((ZoneLink *)entry->link)->zone;
        while (z) {
            tagHOTZONE *other = z->field_c;
            if (other != target) {
                tagHOTZONE *p = *(tagHOTZONE **)((char *)other + 0xb4);
                if (!NColHotZoneIsParent(zone, p))
                    return 1;
            }
            z = z->parent;
        }
        entry = entry->next;
    }
    return 0;
}
