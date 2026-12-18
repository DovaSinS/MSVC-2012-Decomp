#include <map>
#include "pool.h"

struct tagSYM;

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};

struct GroupSharedSymMap {
    typedef const unsigned char *Key;
    typedef std::map<Key, tagSYM *, CompareUTFStrings,
                     UTCPoolAllocator<0, std::pair<Key, tagSYM *> > > Map;
    Map *symbols;
    tagSYM *FindGroupSharedSym(unsigned char *key);
};

typedef GroupSharedSymMap::Map::const_iterator GroupSharedIterator;
template<> __declspec(noinline) bool GroupSharedIterator::operator!=(const GroupSharedIterator &other) const
{
    return !(*this == other);
}

// @ 0x1023e700 exact
tagSYM *GroupSharedSymMap::FindGroupSharedSym(unsigned char *key)
{
    Map::const_iterator found = symbols->find(key);
    if (found != symbols->end())
        return found->second;
    return 0;
}
