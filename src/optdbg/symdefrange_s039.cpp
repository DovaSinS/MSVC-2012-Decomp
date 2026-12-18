#include "fleet/optdbg_s039.h"
#include <new>

namespace OptDbg {

extern char const *g_100163b1;

// @ 0x101dad30 open
// frame: placement-new null check and register choice (esi/edi) differ from the original
SymDefRangeInfo::SymDefRangeInfo(char const *name, unsigned long arg, CV_LVARFLAGS flags)
{
    field_110 = 0;
    Append(g_100163b1);
    field_114 = arg;
    field_118 = flags.bits;
    new (reinterpret_cast<char *>(this) + 0x11c) CPPCollectionClasses::Buffer<0x700, CPPCollectionClasses::PooledMemoryAllocator<8> >;
    field_82c = 0;
    Append(name);
}

} // namespace OptDbg
