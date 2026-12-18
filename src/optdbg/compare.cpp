// SortedArray<ReachingNameRange>::Compare (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace CPPCollectionClasses {

// @ 0x101db680 exact
int SortedArray<OptDbg::ReachingNameRange, 0x40, PooledMemoryAllocator<8> >::Compare(const void *a, const void *b)
{
    const OptDbg::ReachingNameRange *x = (const OptDbg::ReachingNameRange *)a;
    const OptDbg::ReachingNameRange *y = (const OptDbg::ReachingNameRange *)b;
    if (*x < *y)
        return -1;
    return !(*x == *y);
}

} // namespace CPPCollectionClasses
