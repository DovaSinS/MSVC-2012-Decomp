// LocalSymInfo holds the debug range list of a local symbol. Its copy constructor copies the header word and
// delegates the range vector to the standard vector's copy constructor with the compiler's pool allocator.
#include "pool.h"
#include <vector>

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;

struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
    LocalSymInfo(const LocalSymInfo &);
};

// @ 0x1023dd10 exact
LocalSymInfo::LocalSymInfo(const LocalSymInfo &o) : field_0(o.field_0), ranges(o.ranges)
{
}
