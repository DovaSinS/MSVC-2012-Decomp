// Block-level helpers of the new register allocator.
#include "fleet/tuple_s003.h"

// A basic block. The block-start tuple sits in `first`; its `next` is the first tuple of the block.
struct tagBLOCK {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *first;
    Tuple *last;                                  // the block's closing tuple
};

// @ 0x10222200 exact
Tuple *NColGetBlockLoadPositionStart(tagBLOCK *block)
{
    Tuple *t = block->first->next;
    if (t->kind == KIND_LABEL)
        t = t->next;
    return t;
}

// @ 0x1019dbb0 forced 0,3,1,4,2
Tuple *NColGetBlockLoadPosition(tagBLOCK *block)
{
    Tuple *t = block->last->prev;
    while (t->kind != 0xf && ((1 << t->kind) & 0xa0000))
        t = t->prev;
    return t->next;
}
