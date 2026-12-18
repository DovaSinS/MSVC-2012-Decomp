// GrowableBuffer<PooledMemoryAllocator<8> >::Append (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace CPPCollectionClasses {

extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);

// @ 0x101db0f0 forced 0,2,1,3,4,5
void GrowableBuffer<PooledMemoryAllocator<8> >::Append(const void *src, unsigned cb, void **start)
{
    for (;;) {
        if (size + cb <= capacity)
            break;
        Grow(cb);
    }
    unsigned char *dst = (unsigned char *)(data + size);
    memcpy(dst, src, cb);
    size += cb;
    if (start)
        *start = dst;
}

} // namespace CPPCollectionClasses
