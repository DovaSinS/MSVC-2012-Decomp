// Cheap conversion of one range array to minimal tuple regions.
#include "fleet/tuple_s003.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *prev;                            // 0
    tagNCOLTUPRGN *next;                            // 4
    unsigned start;                                 // 8
    unsigned end;                                   // c
};
struct Entry {
    char pad[8];                                    // 0
    unsigned start;                                 // 8
    unsigned end;                                   // c
    unsigned count;                                 // 0x10
    char pad2[4];                                   // 0x14
};
struct tagNCOLRANGE { Entry entries[1]; };

extern "C" char *__fastcall getmem(unsigned, unsigned);

// @ 0x100c9200 open regalloc: the original keeps the running entry pointer in ecx (using [ecx+0x10] for count) and saves ebx in the prologue; this compiler tracks the address of count in eax and defers the push of ebx to the cold second branch, and inverts the out-of-line list-link branch.
tagNCOLTUPRGN *__fastcall NColCheapRangesToMinTupleRegions(tagNCOLRANGE *r, int n, int p3)
{
    if (p3) {
        unsigned count = 0;
        Entry *e = (Entry *)r;
        Entry *last = 0;
        for (int i = n; i; i--, e++) {
            if (e->count > count) {
                count = e->count;
                last = e;
            }
        }
        if (!last)
            return 0;
        tagNCOLTUPRGN *node = (tagNCOLTUPRGN *)getmem(8, 0x10);
        node->start = last->start;
        node->end = last->end;
        return node;
    }
    tagNCOLTUPRGN *prev = 0;
    for (int i = n - 1; i >= 0; i--) {
        Entry *e = &r->entries[i];
        if (!e->count)
            continue;
        tagNCOLTUPRGN *node = (tagNCOLTUPRGN *)getmem(8, 0x10);
        node->start = e->start;
        node->end = e->end;
        if (prev) {
            prev->next = node;
            node->prev = prev;
        }
        prev = node;
    }
    return prev;
}
