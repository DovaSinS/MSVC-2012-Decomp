// Pool allocator and growable buffer from dbg.obj.
#pragma once
#include "dbg.h"

enum tagMEMPOOL;

struct PooledMemoryAllocatorFreelist {
    PooledMemoryAllocatorFreelist *field_0;   // +0: used by the list walk
    PooledMemoryAllocatorFreelist *next;      // +4: next in the list
    unsigned char used;                        // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;                             // +0xc
    // data starts at +0x10
};

namespace CPPCollectionClasses {

template <class Alloc> struct GrowableBuffer;

template <int N>
class PooledMemoryAllocator {
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL);
protected:
    static void *__fastcall AllocBytes(unsigned size);
    friend struct GrowableBuffer<PooledMemoryAllocator<N> >;
};

// A contiguous buffer that grows on demand.
template <class Alloc>
struct GrowableBuffer {
    void *data;                 // +0
    unsigned length;            // +4: the length of the previous allocation
    unsigned size;              // +8
    unsigned char ownsBuffer;   // +0xc

protected:
    void AllocBuffer(unsigned size, bool zero, bool copy);
    void Grow(unsigned amount);
    void SetSize(unsigned size, bool zero, bool copy);
public:
    void Append(const void *src, unsigned len, void **out);
};

}

void *__fastcall getmem(unsigned pool, unsigned size);

typedef CPPCollectionClasses::PooledMemoryAllocator<4> PoolAlloc4;
typedef CPPCollectionClasses::GrowableBuffer<PoolAlloc4> DbgGrowableBuffer;
