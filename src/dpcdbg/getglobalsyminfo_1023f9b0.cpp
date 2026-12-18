#include <map>
#include "pool.h"

struct DATASYMHLSL;
struct tagSYM;
class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};

typedef const unsigned char *SymbolName;
typedef std::map<SymbolName, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<SymbolName, tagSYM *> > > GlobalSymbols;

namespace std {
template <>
__declspec(noinline) bool GlobalSymbols::const_iterator::operator==(const GlobalSymbols::const_iterator &other) const
{
    return _Mynode() == other._Mynode();
}
}

namespace DebugInfoClasses {
class HLSLDbgInfo {
    void *fields[9];
    GlobalSymbols *globalSymbols;
public:
    const DATASYMHLSL *GetGlobalSymInfo(const unsigned char *name);
};

// @ 0x1023f9b0 exact
const DATASYMHLSL *HLSLDbgInfo::GetGlobalSymInfo(const unsigned char *name)
{
    GlobalSymbols::const_iterator found = globalSymbols->find(name);
    if (found == globalSymbols->end())
        return 0;
    return reinterpret_cast<const DATASYMHLSL *>(found->second);
}
}
