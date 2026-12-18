// Leaving a loop zone.
#include "fleet/ncolor_internal_s003.h"

struct tagHOTZONE {
    char pad[0xac];
    void *field_ac;                                 // 0xac
};

tagHOTZONE *NColLeaveHotZone(tagHOTZONE *, tagBLOCK *, int);

// @ 0x101a0470 open other: the original's 134 bytes include a zone-list walk this body omits
tagHOTZONE *NColLeaveLoopZone(tagHOTZONE *zone, tagBLOCK *block)
{
    tagHOTZONE *z = zone;
    while (z) {
        void *n = *(void **)((char *)z + 0x10);
        void *inner = *(void **)((char *)n + 0xac);
        if (!inner || *(void **)((char *)inner + 0x18) != n)
            break;
        if (*(unsigned *)((char *)block + 0xb8) <= *(unsigned *)((char *)inner + 0xb8))
            break;
        void *n2 = *(void **)((char *)z + 0x10);
        void *inner2 = *(void **)((char *)n2 + 0xac);
        if (!inner2 || *(void **)((char *)inner2 + 0x18) != n2 || inner2 != *(void **)((char *)block + 0xac))
            break;
        tagHOTZONE *left = NColLeaveHotZone(z, block, 0);
        if (!left)
            return 0;
        z = (tagHOTZONE *)*(void **)z;
    }
    return z;
}
