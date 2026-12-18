// SymDefRangeInfo methods (optdbg.obj).
#include "fleet/optdbg_s038.h"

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
}

} // namespace OptDbg
