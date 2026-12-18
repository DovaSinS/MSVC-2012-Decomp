// Find the inner loop whose zero-trip test is a given tuple.
#include "tuple.h"

struct tagLOOP {
    tagLOOP *outer;                                 // 0x0
    tagLOOP *inner;                                 // 0x4
    char pad_8[0x10];                               // 0x8
    void *field_18;                                 // 0x18
    void *field_1c;                                 // 0x1c
    void *field_20;                                 // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    Tuple *field_2c;                                // 0x2c
    char pad_30[0x1c];                              // 0x30
    unsigned char flags_4c;                         // 0x4c
};

// @ 0x101aa610 open other: the nested loop walk and both match tests are present; the build lays out the early exits and the out-parameter store differently
int __fastcall LurIsZeroTripTestOfAnInnerLoop(Tuple *t, tagLOOP *loop, tagLOOP *&found)
{
    found = 0;
    if (!loop)
        return 0;
    while (loop) {
        if (loop->flags_4c & 2) {
            Tuple *cand = *(Tuple **)((char *)*(void **)((char *)*(void **)((char *)loop + 0x10) + 8) + 8);
            if (cand == (Tuple *)t->field_2c) {
                Tuple *test = *(Tuple **)((char *)*(Tuple **)((char *)cand + 0x20) + 0x18);
                if ((test->flags & TUPLE_IS_INSTR) && (unsigned)test->opcode == 0x52a) {
                    found = loop;
                    return 1;
                }
                if (*(Tuple **)((char *)test + 0x18) != t)
                    return 0;
            }
        }
        loop = loop->outer;
    }
    return 0;
}
