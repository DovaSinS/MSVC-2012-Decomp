// GrowableBuffer<PooledMemoryAllocator<8> >::Append (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace CPPCollectionClasses {

extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);

// @ 0x101db0f0 open regalloc: cb is kept in ebx in the original, in edi in this build; the loop is rotated as a result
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
