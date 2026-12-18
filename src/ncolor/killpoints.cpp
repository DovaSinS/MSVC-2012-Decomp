// Where each physical register is killed in a lifetime.
#include "fleet/ncolor_internal_s003.h"

extern "C" void *memset(void *, int, size_t);

struct KillNode {
    KillNode *next;                                 // 0x0
    int block;                                      // 0x4
};

struct tagNCOLLIFETIME {
    char pad[0x14];
    KillNode *kills;                                // 0x14
};

struct KillEntry {
    int first;                                      // 0x0
    int last;                                       // 0x4
    int pad[2];                                     // total 0x10
};

extern __declspec(thread) KillEntry *tls_f68c;

// @ 0x100ca260 open regalloc: the original holds the TLS base in ebx and the lifetime in edi across memset; the build spills the base to [ebp-4] and reserves an extra word
void NColSetKillPoints(tagNCOLLIFETIME *life, unsigned start, unsigned end)
{
    KillEntry *table = tls_f68c;
    memset(table + start, 0, (end - start + 1) * sizeof(KillEntry));
    KillNode *node = life->kills;
    while (node) {
        unsigned index = (unsigned)tls_f650[node->block];
        if (!table[index].first) {
            table[index].first = node->block;
            table[index].last = node->block;
        }
        node = node->next;
    }
}
