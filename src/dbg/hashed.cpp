// HashedArray template from dbg.obj.
#include "buffer.h"
#include <string.h>

namespace CPPCollectionClasses {

template <class K, class V, int N, class Alloc>
struct Map {
    struct Pair {
        K key;
        V value;
    };
    struct PairHash {};
};

template <class Row, int N, class Hash, class Alloc>
class HashedArray {
    void ExtendTable(unsigned newSize);
    void SetSize(unsigned n, int);
    void AppendHashed(void *, void *);
    unsigned field_0;
    unsigned field_1810;
    unsigned field_1814;
};

typedef Map<unsigned __int64, unsigned long, 256, PooledMemoryAllocator<4> > TheMap;
typedef TheMap::Pair ThePair;
typedef HashedArray<ThePair, 256, TheMap::PairHash, PooledMemoryAllocator<4> > TheArray;

// @ 0x101be860 open other: the FixedSizeArray local's inline buffer and the HashedArray::Row layout are not yet reconstructed
void TheArray::ExtendTable(unsigned newSize)
{
}

}
