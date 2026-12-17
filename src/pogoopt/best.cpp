// Choosing the best successor and predecessor of a block.
#include "pogo.h"

// @ 0x10214590 open schedule: 64-bit weight comparisons and the bitvector test choose among several equal candidates;
// the original's branch order after each comparison differs from this reconstruction.
tagBLOCK *__fastcall PogoOptFindBestSuccessorFull(tagBLOCK *block, tagBLOCK *other, tagBLOCK *third, unsigned arg)
{
    tagBLOCK *best = nullptr;
    for (tagARC *a = block->successors; a; a = a->next) {
        tagBLOCK *s = a->dest;
        if (s->field_d0 || s->field_d4)
            continue;
        if (s->field_18 & 1)
            continue;
        if (s->weightLo < other->weightLo || s->weightLo > third->weightLo)
            continue;
        if (s->weightLo > block->weightLo)
            continue;
        if (s->field_18 & 0x100000)
            continue;
        if (FbvTestBit(block->bitvec, 0))
            continue;
        if (!best || s->weightLo > best->weightLo)
            best = s;
    }
    return best;
}

// @ 0x10214310 open schedule: mirror of the successor search with predecessor lists; the edge case that returns
// the second argument and the 64-bit division that scales the result have not been matched.
tagBLOCK *__fastcall PogoOptFindBestPredecessorFull(tagBLOCK *block, tagBLOCK *other, tagBLOCK *third, unsigned arg)
{
    tagBLOCK *best = nullptr;
    for (tagARC *a = block->successors; a; a = a->next) {
        tagBLOCK *p = a->dest;
        if (p->field_d0 || p->field_d4 || (p->field_18 & 1))
            continue;
        if (p->weightLo < other->weightLo || p->weightLo > third->weightLo)
            continue;
        if (FbvTestBit(block->bitvec, 0))
            continue;
        if (!best || p->weightLo > best->weightLo)
            best = p;
    }
    if (!best)
        return other;
    return best;
}
