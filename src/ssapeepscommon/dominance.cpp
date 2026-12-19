#include "ssa.h"

struct tagBV;
unsigned char FbvTestBit(tagBV *, unsigned long);

struct DomBlock {
    char pad_0[0x20];
    Tuple *last;                  // 0x20
    char pad_24[0x78];
    tagBV *field_9c;              // 0x9c: the block's dominator bit vector
    char pad_a0[0x18];
    unsigned long field_b8;       // 0xb8: this block's bit number
};

// @ 0x1007da90 forced 0,2,5,3,4,7,6,8,9/1
int PpSsaTup1Dominates2(Tuple *t1, Tuple *t2)
{
    DomBlock *a = (DomBlock *)t1->field_2c;
    DomBlock *b = (DomBlock *)t2->field_2c;
    if (a != b)
        return (unsigned char)FbvTestBit(b->field_9c, a->field_b8);
    Tuple *last = a->last;
    for (;;) {
        if (t1 == t2)
            return 1;
        if (t1 == last)
            return 0;
        t1 = t1->next;
    }
}
