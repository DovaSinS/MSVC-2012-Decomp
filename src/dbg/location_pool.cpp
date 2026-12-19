// build: /Ob1
#include "buffer.h"

struct tagSYMBOL;
struct Location {
    tagSYMBOL *function;
    unsigned long start, end;
    Location *next;
};
struct tagLOCBLK {
    char field_0[0x14];
    Location *locations;
};

// @ 0x1019f870 forced 0,3,4,6,7,1,2/5
void LexicalBlockAddBlockBinaryLocation(tagLOCBLK *block, tagSYMBOL *function, unsigned long offset)
{
    for (Location *loc = block->locations; loc; loc = loc->next) {
        if (loc->function == function) {
            loc->start = offset;
            loc->end = offset;
            return;
        }
    }
    Location *loc = (Location *)getmem(0, sizeof(Location));
    loc->function = function;
    loc->start = offset;
    loc->end = offset;
    loc->next = block->locations;
    block->locations = loc;
}

namespace CPPCollectionClasses {
// @ 0x101a54e0 forced 0,5,7,9,8/1,2,3,6,4
void *PooledMemoryAllocator<0>::AllocBytes(unsigned size)
{
    unsigned rounded = (size + 7) & ~7u;
    // The specialization ignores the argument, so the caller leaves size in ecx.
    PooledMemoryAllocatorFreelist *head = GetFreeListInstance((tagMEMPOOL)size)->next;
    unsigned count = 0;
    for (PooledMemoryAllocatorFreelist *p = head; p && count < 256; p = p->next, ++count) {
        if (!p->used && p->size == rounded) {
            p->used = 1;
            return p + 1;
        }
    }
    PooledMemoryAllocatorFreelist *block =
        (PooledMemoryAllocatorFreelist *)getmem(0, rounded + sizeof(*block));
    block->field_0 = 0;
    block->size = rounded;
    block->next = head;
    block->used = 1;
    if (head)
        head->field_0 = block;
    return block + 1;
}
}
