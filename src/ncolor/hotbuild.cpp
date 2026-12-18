// Building the hot zones from a function's blocks.
#include "fleet/ncolor_internal_s003.h"

extern __declspec(thread) unsigned tls_1073c;
extern unsigned FWvmSafe;
extern __declspec(thread) unsigned tls_dcf4;
extern __declspec(thread) unsigned tls_dd08;

int PogoFgScaleCount(unsigned, unsigned);

struct HotBlock2 {
    char pad[0xac];                                 // 0x0..0xab
    void *zone;                                     // 0xac
    char pad2[8];                                   // 0xb0..0xb7
    unsigned field_b4;                              // 0xb4
    short weight;                                   // 0xbe
    HotBlock2 *next;                                // 0x4 (see walk below)
};

struct tagFUNC {
    char pad[8];                                    // 0x0..7
    HotBlock2 *blocks;                              // 0x8
    char pad2[0xc8];                                // 0xc..0xd3
    unsigned field_d0;                              // 0xd0
    unsigned field_d4;                              // 0xd4
};

struct tagHOTZONE {
    tagHOTZONE *field_0;
    int field_4;
    int field_8;
    int field_c;
    tagHOTZONE *field_18;                           // 0x18
    unsigned field_1c;                              // 0x1c
};

tagHOTZONE *NColLeaveLoopZone(tagHOTZONE *);
tagHOTZONE *NColEnterHotZone(tagHOTZONE *, unsigned, unsigned);
tagHOTZONE *NColLeaveHotZone(tagHOTZONE *, unsigned);
tagHOTZONE *NColFindHotZoneEntryExits(void *);

// @ 0x10082040 open other: not yet reproduced; a walk over the function's blocks that enters and leaves loop and hot zones, with a cold path that scales pogo counts
void NColBuildHotZones(tagFUNC *func)
{
    HotBlock2 *block = func->blocks;
    tagHOTZONE *zone = 0;
    unsigned last = 0;
    while (block) {
        void *z = block->zone;
        if (z) {
            tagHOTZONE *outer = *(tagHOTZONE **)((char *)z + 0x18);
            if (outer && outer->field_18 == (tagHOTZONE *)z) {
                zone = NColLeaveLoopZone(zone);
                last = zone ? zone->field_1c : 0;
            }
        }
        if (tls_1073c == 2 && !tls_dcf4 && !FWvmSafe && !tls_dd08) {
            unsigned count = PogoFgScaleCount(func->field_d0, func->field_d4);
            if ((int)count > (int)last)
                zone = NColEnterHotZone(zone, 0, block->field_b4);
            else if (count < last)
                zone = NColLeaveHotZone(zone, 0);
        } else {
            void *own = *(void **)((char *)block + 0xac);
            if (own && block->weight >= 0)
                zone = NColEnterHotZone(zone, (unsigned short)block->weight, block->field_b4);
        }
        block = *(HotBlock2 **)((char *)block + 4);
    }
    NColFindHotZoneEntryExits(0);
}
