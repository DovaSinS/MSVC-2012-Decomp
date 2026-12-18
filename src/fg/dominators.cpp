// Dominator computation over a flow graph.
#include "flowblocks.h"

struct tagBV;
extern void *__fastcall getmem(unsigned size, unsigned count);
extern tagBV *__fastcall BvAllocPbv(int pool);
extern __declspec(thread) unsigned long tls_index;
extern __declspec(thread) unsigned long tls_5d0;
extern __declspec(thread) unsigned long tls_dc50;
extern unsigned long long BIT_masks[];
extern unsigned long long g_100013b4[];
void __fastcall FgComputeDominatorsGraph(tagFLOWGRAPH *graph);

// @ 0x101094f0 open other: the build allocates the two bit vectors in a different order and keeps the dominator set in registers instead of [ebp-4]; the FgComputeDominatorsGraph call and the set-bit loops are present
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph)
{
    unsigned long count = tls_dc50;

    tagBV *bv = (tagBV *)tls_5d0;
    if (bv) {
        void *next = *(void **)bv;
        tls_5d0 = (unsigned long)next;
        *(void **)bv = nullptr;
        unsigned long flags = *(unsigned char *)((char *)bv + 4) | (count << 8);
        *(unsigned long *)((char *)bv + 4) = flags;
        unsigned words = ((count + 0x3f) >> 6) << 3;
        *(void **)bv = getmem(words, 2);
        *(unsigned char *)((char *)bv + 4) = 2;
        graph->last->marker = (Tuple *)bv;
    }

    tagBV *newBv = (tagBV *)getmem(((count + 0x3f) >> 6) << 3, 2);
    *(unsigned long *)((char *)newBv + 4) = *(unsigned char *)((char *)newBv + 4) | (count << 8);
    *(unsigned char *)((char *)newBv + 4) = 2;
    *(void **)newBv = getmem(((count + 0x3f) >> 6) << 3, 2);

    for (tagBLOCK *b = graph->first; b; b = b->next) {
        tagBV *set = (tagBV *)b->marker;
        if (!set) {
            set = (tagBV *)getmem(8, 2);
            *(unsigned long *)((char *)set + 4) = *(unsigned char *)((char *)set + 4) | (count << 8);
            *(unsigned char *)((char *)set + 4) = 2;
            *(void **)set = getmem(((count + 0x3f) >> 6) << 3, 2);
            b->marker = (Tuple *)set;
        }
        unsigned long long *bits = (unsigned long long *)*(void **)set;
        unsigned full = (count + 0x3f) >> 6;
        unsigned word = full - 1;
        unsigned remaining = count - (word << 6);
        if (remaining != 0x40 && remaining) {
            for (unsigned i = 0; i < remaining; ++i) {
                unsigned idx = (i + (word << 6)) & 0x3f;
                bits[0] |= BIT_masks[idx];
                bits[1] |= g_100013b4[idx];
            }
        } else if (remaining == 0x40) {
            bits[0] = ~0ull;
            bits[1] = ~0ull;
        }
    }

    FgComputeDominatorsGraph(graph);
}

// @ 0x101096a0 open other: the build merges the two bit-vector intersection loops and keeps the worklist in registers; the original has a top-tested outer loop with [ebp-0xc] state
void __fastcall FgComputeDominatorsGraph(tagFLOWGRAPH *graph)
{
    unsigned long count = tls_dc50;
    tagBV *bv = (tagBV *)tls_5d0;
    if (!bv) {
        bv = (tagBV *)getmem(8, 2);
        *(unsigned long *)((char *)bv + 4) = *(unsigned char *)((char *)bv + 4) | (count << 8);
        *(unsigned char *)((char *)bv + 4) = 2;
        *(void **)bv = getmem(((count + 0x3f) >> 6) << 3, 2);
    }

    tagBLOCK *changed = nullptr;
    for (tagBLOCK *b = graph->first; b; b = b->next) {
        if (b->number == -1 || !b->incoming)
            continue;
        tagBV *our = (tagBV *)b->marker;
        unsigned long long *dst = (unsigned long long *)*(void **)our;
        unsigned words = ((*(unsigned long *)((char *)our + 4) >> 8) + 0x3f) >> 6;
        for (tagARC *a = b->incoming->nextIn; a; a = a->nextIn) {
            tagBV *srcSet = (tagBV *)a->source->marker;
            unsigned long long *src = (unsigned long long *)*(void **)srcSet;
            unsigned n = ((*(unsigned long *)((char *)srcSet + 4) >> 8) + 0x3f) >> 6;
            if (n > words)
                n = words;
            for (unsigned i = 0; i < n; ++i)
                dst[i] &= src[i];
        }
        unsigned long long *self = (unsigned long long *)*(void **)our;
        unsigned idx = b->number;
        self[idx >> 6] |= BIT_masks[idx & 0x3f];
        self[idx >> 6] |= g_100013b4[idx & 0x3f];
        if (!changed)
            changed = b;
    }

    if (changed) {
        tagBV *head = (tagBV *)graph->last->marker;
        *(void **)head = bv;
        tls_5d0 = (unsigned long)changed->marker;
        changed->marker = (Tuple *)bv;
    }
}
