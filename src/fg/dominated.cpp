// Finding the blocks dominated by each block in a flow graph.
#include "flowblocks.h"

struct tagBV;
extern tagBV *__fastcall BvAllocPbv(int pool);
extern void *__fastcall getmem(unsigned size, unsigned count);
extern int __fastcall FbvNextEx(tagBV *bv, int *it);
extern tagBLOCK *__fastcall FgFindBlock(int number);
extern __declspec(thread) unsigned long tls_index;
extern __declspec(thread) unsigned long tls_dc48;
extern unsigned long long BIT_masks[];
extern unsigned long long g_100013b4[];
extern unsigned long long BIT_clear_masks[];
extern unsigned long long g_100011b4[];

// @ 0x100839d0 open other: the build keeps the bit-vector iterator in registers and merges the two cold FgFindBlock paths; the original walks [ebp-0x10] and uses [ebp-0x24] for FbvNextEx
void __fastcall FgFindDominatedGraph(tagFLOWGRAPH *graph)
{
    unsigned long count = tls_dc48;

    for (tagBLOCK *b = graph->first; b; b = b->next) {
        tagBV *set = BvAllocPbv(2);
        *(unsigned long *)((char *)set + 4) = *(unsigned char *)((char *)set + 4) | (count << 8);
        *(unsigned char *)((char *)set + 4) = 2;
        *(void **)set = getmem(((count + 0x3f) >> 6) << 3, 2);
        *(void **)((char *)b + 0xa4) = set;
    }

    tagBLOCK *cur = graph->first;
    while (cur) {
        tagBV *our = (tagBV *)cur->marker;
        int it[4] = {0, 0, 0, 0};
        int idx = FbvNextEx(our, it);
        if (idx == -1) {
            cur = cur->next;
            continue;
        }

        tagBLOCK *target = nullptr;
        for (tagBLOCK *b = graph->first; b; b = b->next) {
            if (b->number == idx) {
                target = b;
                break;
            }
            if (b->number > idx) {
                target = FgFindBlock(idx);
                break;
            }
        }
        if (!target) {
            cur = cur->next;
            continue;
        }

        tagBV *dom = (tagBV *)target->marker;
        unsigned long long *bits = (unsigned long long *)*(void **)dom;
        unsigned bit = cur->number;
        bits[bit >> 6] |= BIT_masks[bit & 0x3f];
        bits[bit >> 6] |= g_100013b4[bit & 0x3f];

        unsigned long long lo = it[2];
        unsigned long long hi = it[1];
        if (!(lo | hi)) {
            cur = cur->next;
            continue;
        }
        unsigned b = 0;
        while (b < 64 && !(lo & (1ull << b)))
            ++b;
        unsigned n = (unsigned)(*(unsigned long *)((char *)our + 4) >> 8);
        if (b >= n) {
            cur = cur->next;
            continue;
        }
        lo &= BIT_clear_masks[b & 0x3f];
        hi &= g_100011b4[b & 0x3f];
    }
}
