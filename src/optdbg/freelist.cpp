#include "optdbg.h"

extern __declspec(thread) char tls_6a0[];

namespace CPPCollectionClasses {

// @ 0x101dcc50 exact
PooledMemoryAllocatorFreelist *PooledMemoryAllocator<8>::GetFreeListInstance(tagMEMPOOL pool)
{
    (void)pool;
    return (PooledMemoryAllocatorFreelist *)tls_6a0;
}

} // namespace CPPCollectionClasses
