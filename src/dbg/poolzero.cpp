// build: ltcg /Ob1
// Pool zero only grows by copying the live bytes.
#include "buffer.h"
#include <cstring>

namespace CPPCollectionClasses {

// @ 0x100ffde0 exact
void PooledMemoryAllocator<0>::Reset()
{
    GetFreeListInstance((tagMEMPOOL)0)->field_0 = 0;
    GetFreeListInstance((tagMEMPOOL)0)->next = 0;
}

// @ 0x101a5490 forced 0,3,1,2
void GrowableBuffer<PoolAlloc0>::AllocBuffer(unsigned capacity, bool, bool)
{
    void *p = PoolAlloc0::AllocBytes(capacity);
    size = capacity;
    memcpy(p, data, length);
    if (ownsBuffer && data)
        ((PooledMemoryAllocatorFreelist *)data - 1)->used = 0;
    data = p;
    ownsBuffer = 1;
}

// @ 0x101a5460 exact
void GrowableBuffer<PoolAlloc0>::Grow(unsigned amount)
{
    unsigned half = size >> 1;
    if (amount <= half)
        amount = half;
    AllocBuffer(size + amount, false, true);
}

}
