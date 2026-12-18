// Forward post-dominators of a flow graph.
#include "flowblocks.h"

struct tagBV;
extern tagBV *__fastcall FbvCreate(int pool, unsigned bits);
extern void __fastcall FbvSetBit(tagBV *bv, unsigned bit);
extern tagBV *__fastcall BvAllocPbv(int pool);
extern void __fastcall FbvAnd(tagBV *a, tagBV *b);
extern void __fastcall BvFreePbv(tagBV *bv);
extern void *__fastcall getmem(unsigned size, unsigned count);
extern __declspec(thread) unsigned long tls_index;
extern __declspec(thread) unsigned long tls_dc50;
extern unsigned long long BIT_masks[];
extern unsigned long long g_100013b4[];
extern unsigned long long BIT_clear_masks[];
extern unsigned long long g_100011b4[];

// @ 0x10085e60 open other: the build folds the two bit-vector creation paths into one and iterates the block chain with a bottom test; the original's [ebp-0xc]/[ebp-4] worklist and the FbvAnd cold path are present
void __fastcall FgFindForwardPostDominators(tagFUNC *f)
{
    unsigned long count = tls_dc50;
    tagBV *entry = FbvCreate(2, count);
    f->graph->last->marker = (Tuple *)entry;
    FbvSetBit(entry, 0);

    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        tagBV *set = BvAllocPbv(2);
        *(unsigned long *)((char *)set + 4) = *(unsigned char *)((char *)set + 4) | (count << 8);
        *(unsigned char *)((char *)set + 4) = 2;
        *(void **)set = getmem(((count + 0x3f) >> 6) << 3, 2);
        b->marker = (Tuple *)set;
        unsigned bit = b->number;
        unsigned long long *bits = (unsigned long long *)*(void **)set;
        bits[bit >> 6] |= BIT_masks[bit & 0x3f];
        bits[bit >> 6] |= g_100013b4[bit & 0x3f];
    }

    tagBV *work = FbvCreate(2, count);
    bool changed = false;
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        tagBV *ours = (tagBV *)b->marker;
        unsigned words = ((*(unsigned long *)((char *)ours + 4) >> 8) + 0x3f) >> 6;
        unsigned long long *dst = (unsigned long long *)*(void **)ours;

        bool any = false;
        for (tagARC *a = b->outgoing; a; a = a->nextOut) {
            any = true;
            tagBV *succSet = (tagBV *)a->destination->marker;
            unsigned long long *src = (unsigned long long *)*(void **)succSet;
            for (unsigned i = 0; i < words; ++i)
                dst[i] &= src[i];
        }
        if (!any)
            continue;

        unsigned bit = b->number;
        dst[bit >> 6] |= BIT_masks[bit & 0x3f];
        dst[bit >> 6] |= g_100013b4[bit & 0x3f];

        tagBV *old = (tagBV *)f->graph->last->marker;
        unsigned oldWords = ((*(unsigned long *)((char *)old + 4) >> 8) + 0x3f) >> 6;
        if (oldWords != words)
            changed = true;
        else {
            unsigned long long *p = (unsigned long long *)*(void **)old;
            for (unsigned i = 0; i < words; ++i)
                if (p[i] != dst[i]) { changed = true; break; }
        }
        if (changed) {
            *(void **)old = *(void **)ours;
            f->graph->last->marker = (Tuple *)ours;
        }
    }

    tagBV *last = (tagBV *)f->graph->first;
    (void)last;
    BvFreePbv(work);
}
