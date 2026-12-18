// Filling in which tups of the ranges appear in the tuple list.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) unsigned tls_f674[1];

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                            // 0
    unsigned num;                                       // 4
};
struct Entry {
    unsigned low;                                       // 0
    unsigned high;                                      // 4
    unsigned start;                                     // 8
    unsigned end;                                       // c
    unsigned count;                                     // 10
    char pad[8];                                        // 14
};
struct tagNCOLRANGE { Entry entries[1]; };

// @ 0x100c8980 open regalloc: the original keeps the running entry pointer in edx just past the low/high bounds (using [edx-8] and [edx-4]), the list in edi and the accumulated count in ecx, with three stack locals; this compiler spills the list and uses an extra local, and lays the cold "num below low" block out inline.
unsigned __fastcall NColFillInRangesAppears(tagNCOLTUPNUMLIST *list, tagNCOLRANGE *ranges, int n)
{
    unsigned total = 0;
    if (n <= 0)
        return 0;
    for (int i = 0; i < n; i++) {
        Entry *e = &ranges->entries[i];
        e->start = 0;
        e->end = 0;
        e->count = 0;
        tagNCOLTUPNUMLIST *p = list;
        while (p) {
            unsigned num = p->num;
            if (num < e->low)
                break;
            if (num > e->high)
                break;
            if (!e->count) {
                e->start = num;
                unsigned add = tls_dd08 ? (1u << tls_f674[num]) : 1;
                e->count += add;
                e->end = num;
                total += add;
            }
            p = p->next;
        }
    }
    return total;
}
