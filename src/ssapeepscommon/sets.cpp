#include "ssa.h"

extern __declspec(thread) int tls_index;

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};
extern __declspec(thread) CleanSsaState tls_123e0;

// @ 0x1013f790 open regalloc: the original keeps set in esi and the TLS block in edx across both table lookups; the build uses edx for the set and reloads TLS for each lookup.
Tuple *CleanSsaSearchSetForIntConst(unsigned set)
{
    unsigned s = set;
    if (!s)
        return 0;
    Tuple **tuples = tls_123e0.tuples;
    Tuple *t = tuples[s];
    if (t)
        return t;
    int *previous = tls_123e0.previous;
    t = (Tuple *)previous[s];
    if (!t)
        return 0;
    if (t->kind == 7)
        return t;
    return t->next;
}

// @ 0x101a2920 open regalloc: the original keeps a in ecx, moves b to edi and uses edx for the set id; the build pushes ebx, moves a to ebx and uses edi for the id.
void CleanSsaAddToSet(unsigned a, unsigned b, Tuple *t)
{
    int id = tls_123e0.ids[a];
    if (id) {
        tls_123e0.ids[b] = id;
    } else {
        id = tls_123e0.nextId;
        tls_123e0.nextId = id + 1;
        tls_123e0.ids[a] = id;
    }
    (void)t;
}
