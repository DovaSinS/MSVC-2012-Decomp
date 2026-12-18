// Vectoriser runtime-check bookkeeping.
#include "vect.h"
#include <list>
#include <map>
#include "pool.h"

struct tagDDSortedReferences;

template <int Pool, class T> T *__fastcall Allocate();

typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> DDRefPair;
typedef std::list<DDRefPair, UTCPoolAllocator<33, DDRefPair> > DDRefList;

typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<int, TuplePair> IntTuplePair;
typedef std::map<int, TuplePair, std::less<int>,
                 UTCPoolAllocator<33, IntTuplePair> > IntTuplePairMap;

typedef std::pair<tagDDSortedReferences *, Coefficient *> DDRefCoeffPair;
typedef std::map<tagDDSortedReferences *, Coefficient *,
                 std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, DDRefCoeffPair> > DDRefCoeffMap;

struct DDRuntimeChecks {
    DDRefList *ddRefs;
    IntTuplePairMap *tuplePairs;
    DDRefCoeffMap *ddCoeffs;
    DDRuntimeChecks();
};

// @ 0x10168c20 exact
DDRuntimeChecks::DDRuntimeChecks()
{
    ddRefs = Allocate<33, DDRefList>();
    tuplePairs = Allocate<33, IntTuplePairMap>();
    ddCoeffs = Allocate<33, DDRefCoeffMap>();
}
