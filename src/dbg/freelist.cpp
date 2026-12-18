// The compiler's debug support: pool allocator freelists.
#include "buffer.h"

namespace CPPCollectionClasses {

// One per thread: the freelist of this pool, at offset 0x698 of the thread block.
extern __declspec(thread) PooledMemoryAllocatorFreelist tls_698;

// @ 0x101be910 exact
PooledMemoryAllocatorFreelist *PooledMemoryAllocator<4>::GetFreeListInstance(tagMEMPOOL)
{
    return &tls_698;
}

}
