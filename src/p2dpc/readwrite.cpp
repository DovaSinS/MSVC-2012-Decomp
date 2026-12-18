#include "fleet/p2dpc_s016.h"

template <int N>
void DPCCodeEmitter::GenReadWrite(int a, unsigned int b, const ptrInfo &pi, Tuple *t)
{
    void *p = *(void **)((char *)t + 0x14);
    unsigned int n = *(unsigned int *)((char *)p + 0x30);
    void *q = *(void **)((char *)p + 0x34);
    unsigned int sz = *(unsigned int *)((char *)n + 0x30);
    if (UseDwordType(q)) {
        GenReadDword(q, a ? 0 : sz);
    } else {
        if (*(unsigned int *)((char *)q + 0x10) == 0x5008)
            GenReadDouble(q, sz);
        else
            GenReadMultibyte(q, sz);
    }
}

// @ 0x10227ef0 open frame: the original saves `this` with push ecx; the build's frame differs
template void DPCCodeEmitter::GenReadWrite<1>(int, unsigned int, const ptrInfo &, Tuple *);
