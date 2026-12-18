// Problematic hot zones.
#include "fleet/ncolor_internal_s003.h"

struct tagHOTZONE {
    tagHOTZONE *left;
    tagHOTZONE *right;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    unsigned flags1;
    unsigned flags2;
};

int NColZoneIsProblematic(tagHOTZONE *);

// @ 0x102224a0 open other: partial implementation; the original walks a linked tree of zones and unlinks problematic ones, updating back-pointers through tls_f6ac
void NColPruneProblematicHotZones(tagHOTZONE *zone)
{
    if (!zone)
        return;
    NColPruneProblematicHotZones(zone->left);
    if ((zone->flags1 | zone->flags2) && NColZoneIsProblematic(zone)) {
        tagHOTZONE *l = zone->left;
        tagHOTZONE *r = zone->right;
        if (l)
            l->left = r;
    }
}
