// Orderings of the new allocator's records, for qsort.

// One register candidate; 0x5c bytes, kept in an array.
struct NColCandidate {
    char pad_0[0x48];
    int priority;
    char pad_4c[0x5c - 0x4c];
};

// @ 0x1018e350 forced 0,2,1
int __cdecl NColColPriorityCompare(const void *a, const void *b)
{
    NColCandidate *x = *(NColCandidate **)a;
    NColCandidate *y = *(NColCandidate **)b;
    int d = y->priority - x->priority;
    if (d)
        return d;
    return x - y;                                 // ties keep the array order
}

// A region of the new allocator, as NColTupInOtherRegion walks it: a chain of regions, each with a list of
// position ranges.
struct NColRange {
    NColRange *next;
    int field_4;
    unsigned lo;
    unsigned hi;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    int field_4[3];
    NColRange *ranges;
};

// @ 0x100c9b40 forced 0,7,8,10,11,1,5,2,3,4,6,9
int NColTupInOtherRegion(tagNCOLREGION *region, unsigned pos)
{
    while (region) {
        for (NColRange *r = region->ranges; r; r = r->next)
            if (pos >= r->lo && pos <= r->hi)
                return 1;
        region = region->next;
    }
    return 0;
}
