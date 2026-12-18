#include "fleet/optdbg_s039.h"

extern __declspec(thread) char tls_6a0[];

namespace CPPCollectionClasses {

// (also written as 0x101dcc50 in src/optdbg/collections.cpp, exact there; that one counts)
PooledMemoryAllocatorFreelist *PooledMemoryAllocator<8>::GetFreeListInstance(tagMEMPOOL pool)
{
    (void)pool;
    return (PooledMemoryAllocatorFreelist *)tls_6a0;
}

} // namespace CPPCollectionClasses
