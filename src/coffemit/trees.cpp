// build: ltcg /Ob1
#include "coffemit.h"
#include "pool.h"

struct tagCOFF_SYM;

template<int Pool, class T>
BTree<Pool, T>::BTree(unsigned leaf, unsigned node, int initialCount) throw()
{
    count = initialCount;
    height = 1;
    leafSize = 1u << leaf;
    nodeSize = 1u << node;
    leafBits = leaf;
    nodeBits = node;
    root = getmem(Pool, sizeof(unsigned) + nodeSize * sizeof(void *));
}

// @ 0x10100250 exact
template BTree<10, tagCOFF_PHYSSECT>::BTree(unsigned, unsigned, int);
// @ 0x10100580 exact
template BTree<10, tagCOFF_SYM>::BTree(unsigned, unsigned, int);

template<int Pool, class T, class A, class B, class C>
T *Allocate(A &&a, B &&b, C &&c)
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T(a, b, c);
    return 0;
}

template<int Pool, class T, class A, class B>
T *Allocate(A &&a, B &&b)
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T(a, b);
    return 0;
}

// @ 0x10100210 open frame: the build omits the stack word reserved before saving esi and places the null return before the epilogue
template BTree<10, tagCOFF_PHYSSECT> *Allocate<10, BTree<10, tagCOFF_PHYSSECT>, int, int, int>(int &&, int &&, int &&);
// @ 0x10100550 open frame: LTCG drops the default count as expected but omits the extra stack word at entry
template BTree<10, tagCOFF_SYM> *Allocate<10, BTree<10, tagCOFF_SYM>, int, int>(int &&, int &&);
