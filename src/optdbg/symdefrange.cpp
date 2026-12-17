// SymDefRangeInfo methods (optdbg.obj).
#include "optdbg.h"

namespace OptDbg {

SymDefRangeInfo::SymDefRangeInfo(const char *name, unsigned long size, CV_LVARFLAGS flags)
{
}

// @ 0x101daf70 exact
void SymDefRangeInfo::AddReachingNameRanges(SYM_ENUM_e e, unsigned b, unsigned c,
                                            tagSYMBOL *d, unsigned f, unsigned g, RangeAttrib attrib)
{
    ReachingNameRange r;
    r.field_0 = e;
    r.field_4 = (int)d;
    r.field_8 = f;
    r.field_c = g;
    r.field_10 = c;
    r.field_14 = attrib;
    r.field_18 = b;
    ranges.Append(r);
#include "optdbg.h"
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
