// ReachingNameRange helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dad90 exact
bool ReachingNameRange::operator==(const ReachingNameRange &o) const
{
    return field_0 == o.field_0 && field_18 == o.field_18 && field_4 == o.field_4 &&
           field_10 == o.field_10 && field_8 == o.field_8 && field_c == o.field_c;
}

// @ 0x101dcdc0 open layout: the two identical return blocks were merged; the original's first je targets a duplicate block one byte later
int ReachingNameRange::ProgramKindPriority() const
{
    int pri = ((unsigned)(signed char)field_14 & 2) >> 1;
    if (field_0 == 0x1141)
        return pri + 4;
    if (field_0 == 0x1142)
        return 4 + pri;
    if (field_0 == 0x1143)
        return pri + 2;
    return pri + 4;
}

} // namespace OptDbg
