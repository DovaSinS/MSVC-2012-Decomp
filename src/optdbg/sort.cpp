// SortedArray<T,N,Alloc>::Sort (optdbg.obj).
#include "fleet/optdbg_s038.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *base, unsigned count, unsigned width,
                              int (__cdecl *compare)(const void *, const void *));

namespace CPPCollectionClasses {

// @ 0x101dceb0 exact
void SortedArray<OptDbg::ReachingNameRange, 0x40, PooledMemoryAllocator<8> >::Sort()
{
    qsort(this->data, this->count, 0x1c, Compare);
}

} // namespace CPPCollectionClasses
