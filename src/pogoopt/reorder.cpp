// Reordering traces by impact on affinity.
#include "pogo.h"

// @ 0x102158d0 open other: body is a nested walk of trace/block lists with 64-bit weight sums and graph-edge
// lookups; the exact branch structure that produces the original's block order has not been recovered.
tagTRACE *__fastcall PogoOptReorderTracesImpactAffinityMod(tagFUNC *func, tagTRACE *traces, tagBLOCK *block)
{
    tagTRACE *head = traces;
    if (!traces)
        return head;

    // Clear the "reordered" bit on every trace in the list.
    for (tagTRACE *t = traces; t; t = t->next) {
        for (tagTRACE *u = t->next; u; u = u->next)
            u->flags &= ~2;
        t = t->next;
    }

    tagTRACE *best = head;
    for (tagTRACE *t = traces; t; t = t->next) {
        if (t->flags & 2)
            continue;
        if (t->weightLo == 0 && t->weightHi == 0) {
            PogoOptLayoutTrace(&best, t, nullptr);
            continue;
        }
        // Impact is the sum of the weights of the blocks in the trace whose bit is set in the function's bitvector.
        __int64 impact = 0;
        for (tagBLOCK *b = (tagBLOCK *)t->firstLeaf; b; b = b->next) {
            if (!FbvTestBit(func->flow->firstBlock->bitvec, 0))
                continue;
            if (b->field_18 & 2)
                impact += ((__int64)b->field_18 << 32) | b->weightLo;
        }
        t->weightLo = (unsigned)impact;
        t->weightHi = (unsigned)(impact >> 32);
    }
    return best;
}
