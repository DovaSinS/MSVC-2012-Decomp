// Finding the first available region that overlaps a tuple range.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) unsigned tls_f650[1];
extern __declspec(thread) char *tls_f65c;
extern __declspec(thread) unsigned tls_f690;

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                                // 0
    unsigned low;                                       // 8
    unsigned high;                                      // c
};
struct tagSYM { char pad[0x20]; unsigned symIndex; };

// @ 0x100c9120 open regalloc: the original holds the tls block in a stack local, the low bound in edi, the running tup in esi and the candidate region in edx, stepping arr2 by a fixed 0x5b0 stride and reusing the first region across the loop; this compiler assigns these to different registers and needs another local, and lays the cold return blocks out differently under the profile.
tagNCOLTUPRGN *__fastcall NColFindFirstOverlappingAvailRegion(tagSYM *sym, unsigned lo, unsigned hi)
{
    unsigned *starts = tls_f650;
    tagNCOLTUPRGN **arr = (tagNCOLTUPRGN **)tls_f65c;
    unsigned limit = tls_f690;
    unsigned tup = starts[lo];
    unsigned index = tup * 0x16c + sym->symIndex;
    tagNCOLTUPRGN *first = arr[index];
    tup++;
    for (; tup < limit; tup++) {
        tagNCOLTUPRGN *r = arr[tup * 0x16c + sym->symIndex];
        if (!r || lo > r->high)
            continue;
        if (lo > ((r->high + first->low) >> 1))
            continue;
        if (first->low > hi || first->high < lo)
            continue;
        return first;
        if (r->high >= lo && r->low <= hi) {
            while (r) {
                if (r->high < lo || r->low > hi)
                    break;
                tagNCOLTUPRGN *nx = r->next;
                if (!nx)
                    return r;
                r = nx;
            }
            return 0;
        }
    }
    return 0;
}
