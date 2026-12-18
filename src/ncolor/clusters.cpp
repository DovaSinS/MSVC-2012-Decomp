// Merging two clusters of blocks that share registers.
#include "recon_common.h"

struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;                           // 0x0
    int field_4;
    unsigned lo;                                    // 0x8
    unsigned hi;                                    // 0xc
    char pad[0xc];
    unsigned field_1c;
};

// @ 0x10188ac0 open other: the cluster-index table walk and the order in which the low and high bounds are merged need the exact slot layout before the register choices settle
tagNCOLCLUSTER *NColMergeClusters(tagNCOLCLUSTER *a, tagNCOLCLUSTER *b, unsigned index, int flag)
{
    tagNCOLCLUSTER *result = a;
    if (flag) {
        tagNCOLCLUSTER *walk = a;
        while (walk && walk->field_4 != (int)index)
            walk = walk->next;
        if (!walk)
            return a;
        tagNCOLCLUSTER *prev = walk;
        walk = walk->next;
        if (walk && walk->field_4 == (int)index) {
            prev->next = walk->next;
            b->field_1c += walk->field_1c;
            ClusterSlot *slots = tls_f680 + index * 0x18 / sizeof(ClusterSlot);
            unsigned count = walk->hi - walk->lo + 1;
            for (unsigned i = 0; i < count; i++) {
                void *p = (char *)slots + i * 0x18;
                if (*(void **)p == walk)
                    *(void **)p = prev;
                else if (*((void **)p + 1) == walk)
                    *((void **)p + 1) = prev;
            }
            if (walk->lo < b->lo)
                b->lo = walk->lo;
            if (walk->hi > b->hi)
                b->hi = walk->hi;
        }
    } else {
        ClusterSlot *slots = tls_f680 + index * 0x18 / sizeof(ClusterSlot);
        result = (tagNCOLCLUSTER *)((char *)slots + 4);
    }
    return result;
}
