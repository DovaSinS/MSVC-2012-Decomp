// Count the blocks belonging to a loop and to its nested loops.
#include "tuple.h"

struct tagLOOP {
    tagLOOP *inner;                                 // 0x4
    char pad_8[0x10];                               // 0x8
    void *first;                                    // 0x14
    void *last;                                     // 0x18
    char pad_1c[0x24];                              // 0x1c
    void *reuse;                                    // 0x40
};

int __fastcall LurBlockCountOfLoop(tagLOOP *loop);

// @ 0x101a03b0 open other: the block walk, the nested-loop recursion and the reuse-count scaling are present; the build's branch order differs
int __fastcall LurBlockCountOfLoop(tagLOOP *loop)
{
    int count = 0;
    void *end = *(void **)((char *)loop + 0x18);
    for (void *p = loop->first; p != end; p = *(void **)p) {
        if (*(tagLOOP **)((char *)p + 0xac) == loop) {
            ++count;
        } else {
            tagLOOP *child = loop->inner;
            if (child) {
                int sub = LurBlockCountOfLoop(child);
                void *reuse = child->reuse;
                if (reuse) {
                    int n = *(int *)((char *)reuse + 0x10);
                    int m = *(int *)((char *)reuse + 0x14);
                    if (n > 0)
                        count += (n + m) * sub;
                    else
                        count += sub;
                } else {
                    count += sub;
                }
                child = child->inner;
            }
        }
    }
    return count;
}
