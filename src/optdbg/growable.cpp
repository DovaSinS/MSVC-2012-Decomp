// GrowableBuffer<PooledMemoryAllocator<8> > methods (optdbg.obj).
// build: ltcg
#include "fleet/optdbg_s038.h"

namespace CPPCollectionClasses {

extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);

// @ 0x101dafc0 exact
void GrowableBuffer<PooledMemoryAllocator<8> >::AllocBuffer(unsigned cb, bool keep, bool zero)
{
    char *nb = (char *)PooledMemoryAllocator<8>::AllocBytes(cb);
    capacity = cb;
    memcpy(nb, data, size);
    if (owns && data)
        data[-8] = 0;
    data = nb;
    owns = true;
}

// @ 0x101dcd40 exact
void GrowableBuffer<PooledMemoryAllocator<8> >::Grow(unsigned cb)
{
    unsigned cap = capacity;
    unsigned half = cap >> 1;
    if (cb <= half)
        cb = half;
    AllocBuffer(cap + cb, false, false);
}

} // namespace CPPCollectionClasses
