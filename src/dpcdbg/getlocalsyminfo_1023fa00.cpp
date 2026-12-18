#include "pool.h"
#include <map>
#include <vector>

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;

struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
    LocalSymInfo(const LocalSymInfo &);
};

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};

typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
                 UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;

namespace std {
template <> __declspec(noinline) bool LocalSymMap::const_iterator::operator==(
    const LocalSymMap::const_iterator &right) const
{
    return _Mynode() == right._Mynode();
}
}

namespace DebugInfoClasses {
class HLSLDbgInfo {
    void *fields[8];
    LocalSymMap *localSymbols;
    void *map2;
public:
    const LocalSymInfo *GetLocalSymInfo(const unsigned char *name);
};

// @ 0x1023fa00 exact
const LocalSymInfo *HLSLDbgInfo::GetLocalSymInfo(const unsigned char *name)
{
    LocalSymMap::const_iterator symbol = localSymbols->find(name);
    return symbol == localSymbols->end() ? 0 : &symbol->second;
}
}
