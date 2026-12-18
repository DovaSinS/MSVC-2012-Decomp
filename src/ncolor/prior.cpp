// Choosing the region with the highest priority below a tup, for the new allocator.
struct tagNCOLREGION;

struct PriorTupRange {
    PriorTupRange *next;                            // 0x0
    char field_4[8];
    unsigned end;                                   // 0xc: last tup of the range, inclusive
};

struct PriorRegion {
    PriorRegion *next;                              // 0x0 (tagNCOLREGION::field_0)
    char field_4[0xc];
    PriorTupRange *ranges;                          // 0x10
};

struct tagNCOLLIFETIME {
    char field_0[8];
    PriorRegion *regions;                           // 0x8
};

// Of the regions whose last tup is below limit, the one with the greatest last tup. Its tup is returned
// through bestOut.
// @ 0x100c8b90 forced 0,7,8,9,1,6,2,3,4,5
tagNCOLREGION *NColRegionPrior(tagNCOLLIFETIME *life, unsigned limit, unsigned *bestOut)
{
    tagNCOLREGION *bestRegion = 0;
    unsigned best = 0;
    for (PriorRegion *r = life->regions; r; r = r->next)
        for (PriorTupRange *t = r->ranges; t; t = t->next)
            if (limit > t->end && t->end > best) {
                best = t->end;
                bestRegion = (tagNCOLREGION *)r;
            }
    *bestOut = best;
    return bestRegion;
}
