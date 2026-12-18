// The compiler's debug support: pool allocator freelists.
#include "buffer.h"

namespace CPPCollectionClasses {

// @ 0x1011da80 exact
template PooledMemoryAllocatorFreelist *PooledMemoryAllocator<0>::GetFreeListInstance(tagMEMPOOL);

// @ 0x101be910 exact
template PooledMemoryAllocatorFreelist *PooledMemoryAllocator<4>::GetFreeListInstance(tagMEMPOOL);

}
