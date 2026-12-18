#include "ssa.h"

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};

extern __declspec(thread) CleanSsaState tls_123e0;

// Give `b` the same subset as `a`, and record `t` as that subset's tuple.
// @ 0x1021f040 open regalloc: the original puts b in ebx, the subset id in edx and the new id in edi; the build rotates these and is two bytes shorter
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t)
{
    unsigned second = b;
    unsigned id = tls_123e0.ids[a];
    if (!id) {
        id = tls_123e0.nextId;
        tls_123e0.nextId = id + 1;
        tls_123e0.ids[a] = id;
    }
    unsigned other = tls_123e0.nextId;
    tls_123e0.nextId = other + 1;
    tls_123e0.previous[other] = id;
    tls_123e0.ids[second] = other;
    if (t) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
        copy->next = tls_123e0.tuples[other];
        tls_123e0.tuples[other] = copy;
    }
}
