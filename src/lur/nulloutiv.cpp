// Clear per-loop IV information, clearing the opposite flag on the affected symbols.
#include "tuple.h"

struct tagLOOP;
void __fastcall LurNullOutIvInformation(tagLOOP *loop);

struct IvNode {
    Tuple *symHolder;                               // 0x0
    char pad_4[4];                                  // 0x4
    char pad_8[0x40];                               // 0x8
    int field_48;                                   // 0x48
};

struct tagLOOP {
    tagLOOP *outer;                                 // 0x0
    tagLOOP *inner;                                 // 0x4
    char pad_8[0x38];                               // 0x8
    IvNode *ivs;                                    // 0x40
    IvNode *secondary;                              // 0x44
};

// @ 0x10178f90 open other: the two symbol-flag clears and the recursive inner/outer walks are present, but the compiler's register and block placement differ
void __fastcall LurNullOutIvInformation(tagLOOP *loop)
{
    if (!loop)
        return;
    IvNode *iv = loop->ivs;
    if (iv) {
        LurNullOutIvInformation(loop->inner);
        if (!iv->field_48) {
            for (IvNode *p = loop->secondary; p; p = *(IvNode **)((char *)p + 0x14)) {
                Tuple *sym = *(Tuple **)((char *)p);
                Tuple *holder = *(Tuple **)((char *)sym + 0x24);
                *(unsigned short *)((char *)holder + 0x3a) &= 0xfffe;
            }
        }
    } else {
        Tuple *sym = *(Tuple **)((char *)loop->secondary);
        Tuple *holder = *(Tuple **)((char *)sym + 0x24);
        *(unsigned short *)((char *)holder + 0x3a) &= 0xfffe;
    }
    LurNullOutIvInformation(loop->outer);
}
