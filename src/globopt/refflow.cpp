// Whether an expression is used or defined along the flow path between two tuples.
#include "tuple.h"

struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;                        // 0
    tagARC *nextIn;                         // 4
    tagBLOCK *source;                       // 8
    tagBLOCK *destination;                  // 0xc
};
struct tagBLOCK {
    tagBLOCK *next;                         // 0
    char pad_4[8];
    tagARC *outgoing;                       // 0xc
    char pad_10[0xc];
    Tuple *marker;                          // 0x1c
    Tuple *last;                            // 0x20
};

Tuple *__fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);

// @ 0x1015f550 open regalloc: the original keeps b in edx across FindBlock and shares one call site; ours moves it into ebx and duplicates the final call
unsigned char __fastcall GoptReferencedInFlow(Tuple *a, Tuple *b, Tuple *c)
{
    tagBLOCK *ba = Tuple::FindBlock(a);
    tagBLOCK *bb = Tuple::FindBlock(b);
    Tuple *start = a;
    Tuple *end = b;
    if (ba != bb) {
        tagBLOCK *blk = ba;
        while (blk != bb) {
            end = blk->last;
            if (ItfUseOrDefInRange(start, end, c))
                return 1;
            blk = blk->outgoing->destination;
            start = blk->marker;
        }
        end = b;
    }
    return ItfUseOrDefInRange(start, end, c) != 0;
}
