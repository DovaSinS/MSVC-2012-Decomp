// Walk a region's instruction list for the value that defines a region constant.
#include "globopt.h"

struct tagLOOP {
    char pad_0[0x10];
    void *field_10;                             // +0x10
};

struct ConstRegion {
    char pad_0[0x1c];
    Tuple *first;                               // +0x1c
    Tuple *last;                                // +0x20
    char pad_24[0xc];
    Tuple *def;                                 // +0x30
    Tuple *leaf;                                // +0x34
};

// @ 0x101596a0 open regalloc: the original keeps the region in ebp-4 and the candidate tuple in esi and uses a top-tested loop; this build recomputes the type from the tuple and the compiler emitted a bottom-tested loop in different registers
Tuple *LoptGetRegionConstantValue(Tuple *t, tagLOOP *loop)
{
    unsigned depth = 1;
    unsigned bits = 1u << t->type.BaseType();
    if ((bits & 0x180) != 0)
        return 0;
    ConstRegion *region = (ConstRegion *)loop->field_10;
    Tuple *p = region->first->next;
    if (p == region->last)
        return 0;
    while (p != region->last) {
        if (p->opcode == 0x510) {
            if (Tuple::CmpLeafs(region->leaf, t) != 0) {
                Tuple *src = region->def;
                unsigned newBits = depth << src->type.BaseType();
                if ((newBits & 0x180) == 0)
                    return 0;
                return src;
            }
            p = region->first->next;
        } else {
            p = p->next;
        }
    }
    return 0;
}
