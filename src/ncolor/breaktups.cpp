// Breaking a tuple region at points where flow does not fall through.
#include "fleet/tuple_s003.h"

extern __declspec(thread) unsigned tls_f650[1];
extern __declspec(thread) void *tls_f64c[1];
extern __declspec(thread) char *tls_f648;

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                                // 0
    tagNCOLTUPRGN *field_4;                             // 4
    unsigned low;                                       // 8
    unsigned high;                                      // c
};
struct Block { char pad[0x24]; unsigned field_24; };
struct Entry { char pad[0x20]; unsigned value; };

extern "C" {
    char __fastcall sub_10187420(void *, void *);                                           // NColBlIsSucc
    char *__fastcall sub_10128440(unsigned, unsigned);                                      // getmem
}

// @ 0x10186fa0 open regalloc: the original keeps the tls block in a stack local, the low index in esi, the running block in edx and the byte stride in ebx, and allocates a new region with a cold call; this compiler assigns these to different registers and needs a different frame, and lays the profile-selected blocks out differently.
void __fastcall NColBreakUpTups(tagNCOLTUPRGN *region)
{
    unsigned lo = tls_f650[region->low];
    unsigned hi = tls_f650[region->high];
    if (lo == hi)
        return;
    while (lo != hi) {
        void *cur = tls_f64c[lo];
        unsigned stride = (lo + 1) * 0x34;
        void *next = tls_f64c[lo + 1];
        if (sub_10187420(cur, next)) {
            lo++;
            continue;
        }
        tagNCOLTUPRGN *n = (tagNCOLTUPRGN *)sub_10128440(0x10, 8);
        n->field_4 = region;
        n->low = ((Entry *)(tls_f648 + stride + 0x24))->value - 1;
        n->high = region->high;
        n->next = region->next;
        region->next = n;
        region->high = n->low;
        lo++;
    }
}
