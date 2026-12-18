#include <map>
#include "pool.h"

class Tuple;
struct HLSLCodeSegLoc;

typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > LocationMap;

template <>
bool LocationMap::const_iterator::operator==(const LocationMap::const_iterator &) const;

class TupleToHLSLCodeSegLocMap {
    unsigned char field_0[0x10];
    LocationMap *locations;

public:
    const HLSLCodeSegLoc *GetTupleHLSLCodeLoc(Tuple *tuple);
};

// @ 0x1023fab0 exact
const HLSLCodeSegLoc *TupleToHLSLCodeSegLocMap::GetTupleHLSLCodeLoc(Tuple *tuple)
{
    LocationMap *map = locations;
    LocationMap::iterator found = map->find(reinterpret_cast<const unsigned &>(tuple));
    if (found == map->end())
        return 0;
    return reinterpret_cast<const HLSLCodeSegLoc *>(found->second);
}
