// HashedArray template from dbg.obj.
#include "buffer.h"
#include <string.h>

namespace CPPCollectionClasses {

template <class K, class V, int N, class Alloc>
struct Map {
    struct Pair {
        K key;
        V value;
        bool operator==(const Pair &other) const;
    };
    struct PairHash {};
};

template <class T, int N, class Alloc>
class FixedSizeArray : public Buffer<N * sizeof(T), Alloc> {
    unsigned count;
public:
    void ZeroAll();
};

template <class T, int N, class Hash, class Alloc>
class HashedArray {
public:
    struct Row {
        T item;
        unsigned field_10, field_14;
    };
private:
    void ExtendTable(unsigned newSize);
    void SetSize(unsigned n, int);
    void AppendHashed(void *, void *);
    FixedSizeArray<Row, N, Alloc> rows;
    unsigned field_1814;
};

typedef Map<unsigned __int64, unsigned long, 256, PooledMemoryAllocator<4> > TheMap;
typedef TheMap::Pair ThePair;
typedef HashedArray<ThePair, 256, TheMap::PairHash, PooledMemoryAllocator<4> > TheArray;

// @ 0x1018d350 forced 0,1,2,4,3
bool ThePair::operator==(const ThePair &other) const
{
    return key == other.key;
}

// @ 0x100fe5a0 exact
void FixedSizeArray<TheArray::Row, 256, PoolAlloc4>::ZeroAll()
{
    memset(data, 0, count * sizeof(TheArray::Row));
}

// @ 0x101be860 open other: the FixedSizeArray local's inline buffer and the HashedArray::Row layout are not yet reconstructed
void TheArray::ExtendTable(unsigned newSize)
{
}

}
