// Dominator-tree setup and the forward-edge list.
#include "ssa.h"

// @ 0x10084c10 open schedule: the three allocations and the block walk are ordered differently in the original
void SsaComputeDomTree(tagFUNC *func)
{
    tls_114d4 = 0;
    unsigned bytes = tls_dc50 * 4;
    tls_114d0 = (int *)getmem(MEMPOOL_17, bytes);
    tls_114ec = getmem(MEMPOOL_17, bytes);
    tls_114f0 = getmem(MEMPOOL_17, bytes);
    tagBV *bv = (tagBV *)BvAllocPbv(MEMPOOL_17);
    *(unsigned char *)((char *)bv + 4) = 0x17;
    tls_114f4 = bv;
    tagGRAPH *graph = func->graph;
    GrInitUnvisited(graph);
    GrInitUnvisited2(graph);
    SsaDeriveDomTree(*(tagBLOCK **)graph);
    for (tagBLOCK *b = *(tagBLOCK **)((char *)graph + 4); b; b = b->next) {
        if (*(int *)((char *)b + 0x70) == 0)
            tls_114d0[tls_114d4++] = (int)b;
    }
}

struct ForwardEdge {
    int field_0;                                        // 0x0
    int field_4;                                        // 0x4, kind
    void *field_8;                                      // 0x8
};

// @ 0x1008f680 open schedule: the build uses a frame pointer and a different set of registers for the growth path
unsigned SsaAddForwardEdge()
{
    unsigned count = tls_114dc;
    unsigned capacity = tls_114e0;
    if (count + 2 == capacity) {
        unsigned newcap = capacity * 6 / 5;
        if (newcap < count + 12)
            newcap = count + 12;
        ForwardEdge *fresh = (ForwardEdge *)getmem(MEMPOOL_1a, newcap * sizeof(ForwardEdge));
        memcpy(fresh, tls_114cc, (count + 2) * sizeof(ForwardEdge));
        tls_114e0 = newcap;
        tls_114cc = (SsaDefUses *)(void *)fresh;
    }
    ++tls_114dc;
    unsigned index = tls_114dc;
    ForwardEdge *table = (ForwardEdge *)(void *)tls_114cc;
    table[index].field_4 = 2;
    table[index].field_0 = 0;
    table[index].field_8 = getmem(MEMPOOL_1a, 0x10);
    return index;
}
