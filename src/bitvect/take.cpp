#include "storage.h"

struct ThreadState {
    char field_0[0x5c0];
    tagBV *vectors[47];
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x10126710 open 52% regalloc: the original computes the indexed offset separately from the TLS base; speed:on still combines them
tagBV *BvAllocPbv(tagMEMPOOL pool)
{
    ThreadState *state = &tls_8;
    tagBV *bv = state->vectors[pool];
    if (!bv)
        return (tagBV *)getmem(pool, sizeof(tagBV));
    state->vectors[pool] = bv->nextFree;
    bv->head = 0;
    return bv;
}
