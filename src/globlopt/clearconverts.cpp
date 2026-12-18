// Clearing the hoistable flag on convert tuples in a loop's scratch chains.
#include "tuple.h"

struct ConvNode {
    ConvNode *next;                                // 0
    char pad_4[0x18];
    Tuple *chain;                                  // 0x1c
    Tuple *end;                                    // 0x20
};

struct tagLOOP {
    char pad_0[0x14];
    ConvNode *first;                               // 0x14
    ConvNode **end;                                // 0x18
};

// @ 0x10194e20 forced 0,5,6,7,1,4,2,3
void __fastcall LoptClearHoistableConverts(tagLOOP *loop)
{
    ConvNode *node = loop->first;
    while (node != *loop->end) {
        Tuple *t = node->chain;
        while ((t = t->next) != node->end) {
            if (t->opcode == 0x514)
                t->flags &= ~4;
        }
        node = node->next;
    }
}
