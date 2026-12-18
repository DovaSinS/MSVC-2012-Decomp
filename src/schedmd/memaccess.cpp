// Whether a tuple has an operand that touches memory, for the throughput and stall models.
#include "tuple.h"

// `which` picks the destination chain; otherwise the source chain is scanned when `scanSrc` is set.
// A kind of 6, 3, 4 or 2 denotes an operand that reads or writes memory.
// @ 0x100e4d10 open regalloc: the original keeps the tuple in esi and the chain walk in edx with an unrotated loop; this compiler keeps the walk in esi (or rematerialises the chain head) and rotates the loop.
int __fastcall SchmdHasMemoryAccesses(Tuple *t, int which, int scanSrc)
{
    if (which) {
        for (Tuple *e = t->dst; e; e = e->next) {
            unsigned char kind = e->kind;
            if (kind == 6 || ((1u << kind) & 0x18) || kind == 2)
                return 1;
        }
        return 1;
    }
    if (!scanSrc)
        return 0;
    for (Tuple *e = t->src; e; e = e->next) {
        unsigned char kind = e->kind;
        if (kind == 6 || ((1u << kind) & 0x18) || kind == 2)
            return 1;
    }
    return 0;
}
