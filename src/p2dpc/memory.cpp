#include "fleet/p2dpc_s016.h"

// The emitter's vtable, used for the virtual memory-operation methods.  Slots 7 and 8
// are GenMemOp3 and GenMemOp4; the earlier slots are filled with placeholders so the
// offsets match the original.
struct MemOpVtbl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void GenMemOp3(unsigned int tmp, unsigned int a, const ptrInfo &pi, Tuple *t,
                           unsigned b, unsigned c, BASE_TYPE_ID_TYPE type, unsigned d);
    virtual void GenMemOp4(unsigned int tmp, unsigned int a, const ptrInfo &pi, Tuple *t,
                           unsigned b, unsigned c, BASE_TYPE_ID_TYPE type, unsigned d);
};

template <int N>
void DPCCodeEmitter::GenMemoryOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned b, unsigned c,
                                 BASE_TYPE_ID_TYPE type, unsigned d)
{
    unsigned int tmp = GenMemResourceNameToTmp(a, pi);
    MemOpVtbl *self = (MemOpVtbl *)this;
    if (N == 4)
        self->GenMemOp3(tmp, a, pi, t, b, c, type, d);
    else
        self->GenMemOp4(tmp, a, pi, t, b, c, type, d);
}

// @ 0x102273b0 exact
template void DPCCodeEmitter::GenMemoryOp<4>(unsigned int, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);

// @ 0x102276d0 exact
template void DPCCodeEmitter::GenMemoryOp<5>(unsigned int, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
