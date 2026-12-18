#include "fleet/p2dpc_s016.h"

struct MemOp1Vtbl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void GenMemOp1(unsigned int tmp, unsigned int extra, Tuple *t);
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
};

struct EmitterD8 { char pad[0xd8]; unsigned int d8; };
struct PtrInfo20 { char pad[0x20]; unsigned int f20; };

template <int N>
void DPCCodeEmitter::GenMemoryOp(unsigned int a, const ptrInfo &pi, Tuple *t, unsigned b, unsigned c,
                                 BASE_TYPE_ID_TYPE type, unsigned d)
{
    unsigned int tmp = GenMemResourceNameToTmp(a, pi);
    MemOp1Vtbl *self = (MemOp1Vtbl *)this;
    if (N == 2) {
        if (a <= ((EmitterD8 *)this)->d8)
            self->GenMemOp1(tmp, 0, t);
        else
            self->GenMemOp1(tmp, ((PtrInfo20 *)&pi)->f20, t);
    }
}

// @ 0x10226e50 exact
template void DPCCodeEmitter::GenMemoryOp<2>(unsigned int, const ptrInfo &, Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
