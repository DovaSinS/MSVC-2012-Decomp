// Array<T,N,Alloc>::Append wrappers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace CPPCollectionClasses {

// @ 0x101db070 exact
void Array<char, 0x100, PooledMemoryAllocator<8> >::Append(const char &value)
{
    GrowableBuffer<PooledMemoryAllocator<8> >::Append(&value, 1, 0);
    ++count;
}

// @ 0x101db090 exact
void Array<CV_LVAR_ADDR_GAP, 0x40, PooledMemoryAllocator<8> >::Append(const CV_LVAR_ADDR_GAP &value)
{
    GrowableBuffer<PooledMemoryAllocator<8> >::Append(&value, 4, 0);
    ++count;
}

// @ 0x101db0b0 exact
void Array<CV_LVAR_ADDR_RANGE, 0x40, PooledMemoryAllocator<8> >::Append(const CV_LVAR_ADDR_RANGE &value)
{
    GrowableBuffer<PooledMemoryAllocator<8> >::Append(&value, 8, 0);
    ++count;
}

// @ 0x101db0d0 exact
void Array<OptDbg::ReachingNameRange, 0x40, PooledMemoryAllocator<8> >::Append(const OptDbg::ReachingNameRange &value)
{
    GrowableBuffer<PooledMemoryAllocator<8> >::Append(&value, 0x1c, 0);
    ++count;
}

} // namespace CPPCollectionClasses
