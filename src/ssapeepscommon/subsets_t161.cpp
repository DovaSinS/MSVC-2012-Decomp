#include "ssa.h"

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};

extern __declspec(thread) CleanSsaState tls_123e0;

// Give `b` the same subset as `a`, and record `t` as that subset's tuple.
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t);

// @ 0x10197840 exact
unsigned __fastcall CleanSsaMakeSet(unsigned idx, Tuple *t)
{
    unsigned id = tls_123e0.nextId;
    tls_123e0.nextId = id + 1;
    tls_123e0.ids[idx] = id;
    if (t) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
        copy->next = 0;
        tls_123e0.tuples[id] = copy;
    }
    return id;
}
