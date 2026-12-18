// Adding a preferred-register range to a lifetime.
#include "fleet/ncolor_s003.h"

struct PrefRange {
    PrefRange *next;                                // 0x0
    PrefRange *prev;                                // 0x4
    unsigned field_8;                               // 0x8
    unsigned field_c;                               // 0xc
};

struct tagNCOLLIFETIME {
    char pad[0x38];
    PrefRange *prefHead;                            // 0x38
    PrefRange *prefTail;                            // 0x3c
};

char *getmem(unsigned, unsigned);
extern __declspec(thread) PrefRange *tls_f6a0[];

// @ 0x101850c0 open regalloc: the original keeps the new range in ecx; the build spills it to [ebp-4]
void NColAddRegPrefRange(tagNCOLLIFETIME *life, unsigned start, unsigned reg)
{
    PrefRange *n = (PrefRange *)getmem(0x10, sizeof(PrefRange));
    life->prefTail = n;
    n->field_c = reg;
    n->field_8 = start;
    PrefRange *head = life->prefHead;
    unsigned index = *(unsigned *)((char *)head + 0x20);
    PrefRange **link = &tls_f6a0[index];
    while (*link && (*link)->field_8 < start)
        link = &(*link)->next;
    if (!*link) {
        *link = n;
        n->prev = 0;
        return;
    }
    PrefRange *cur = *link;
    if (cur->field_8 >= start) {
        n->next = cur;
        n->prev = cur->prev;
        if (cur->prev)
            cur->prev->next = n;
        cur->prev = n;
    }
}
