#include "ssa.h"

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char pad[8];           // 0x04
    tagBLOCK *child;                // 0x0c
    unsigned char pad2[8];          // 0x10
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

typedef Tuple *(__fastcall *PropagateCB)(Tuple *, Tuple *, Tuple *);

// Test whether a peephole can be propagated backwards through a block tree.
// @ 0x1021f0d0 exact
int __fastcall PpCanPropagateBackwardStep(Tuple *t, tagBLOCK *b, PropagateCB cb)
{
    if (cb(b->first, b->last, t))
        return 0;
    b->flags |= 0x100000;
    for (tagBLOCK *p = b->child; p; p = p->next) {
        tagBLOCK *q = p->child;
        if (q->flags & 0x100000)
            continue;
        if (!PpCanPropagateBackwardStep(t, q, cb))
            return 0;
    }
    return 1;
}
