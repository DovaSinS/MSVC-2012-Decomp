#include "ssa.h"

extern __declspec(thread) int tls_index;

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};
extern __declspec(thread) CleanSsaState tls_123e0;

// @ 0x101a05d0 open regalloc: the original keeps set in ebx, t in eax and the copy in edi and reloads the tuples pointer twice; the build caches the pointer in edx and drops ebx.
void CleanSsaAddToSetData(unsigned set, Tuple *t)
{
    unsigned s = set;
    Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
    Tuple **tuples = tls_123e0.tuples;
    copy->next = tuples[s];
    tuples[s] = copy;
}
