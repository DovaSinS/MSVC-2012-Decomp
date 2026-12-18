// Applying the loop optimisations once a loop has been checked.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;
extern int GoptLoopOptimizeThreshold;

struct tagLOOP {
    char pad_0[4];
    tagLOOP *next;
    char pad_8[0xc];
    tagBLOCK *first;        // 0x14
    tagBLOCK *last;         // 0x18
    void *field_1c;
    void *field_20;
    char pad_24[0x28];
    unsigned char flags_4c;
};

void GoptCheckLoop(tagLOOP *loop);
void GoptCalcLoopDataFlow(tagLOOP *loop, int arg);
void GoptListInit();
void GoptListTerm();
void LoptOptimizeBlocks(tagLOOP *loop, tagFUNC *fn, int arg);
void LoptDeadStores(tagLOOP *loop, int arg);
void LoptUpdateLoopAltered(tagLOOP *loop);
void LoptOptimizeLoop(tagLOOP *loop, tagFUNC *fn);
void GoptOptimizeLoop(tagLOOP *loop, tagLOOP *sub);
void GoptCodeMotionBlock(tagBLOCK *blk, tagLOOP *loop, tagFUNC *fn);

static int LoopIsSmall(tagLOOP *loop)
{
    int n = *(int *)((char *)loop->last + 0xb8) - *(int *)((char *)loop->first + 0xb8) + 1;
    return n <= GoptLoopOptimizeThreshold;
}

// @ 0x1015c4c0 open other: the original keeps the loop, its nested loop and the TLS pointer in registers across the whole routine and tail-merges the two data-flow updates; this build reloads them and duplicates the blocks
void __fastcall GoptOptimizeLoopHelper(tagLOOP *loop, tagFUNC *fn)
{
    if (loop->next) {
        for (tagLOOP *sub = loop->next; sub; sub = sub->next)
            GoptOptimizeLoop(sub, sub);
        return;
    }

    GoptCheckLoop(loop);
    if (loop->flags_4c & 5)
        return;

    unsigned char *t = tls;
    *(t + 0xde64) = 0;
    if (!LoopIsSmall(loop))
        return;

    GoptCalcLoopDataFlow(loop, 0);
    *(int *)(t + 0xde28) = *(int *)((char *)loop->first + 0x54);
    if (loop->field_1c)
        *(int *)(t + 0xde2c) = *(int *)((char *)loop->field_1c + 0x54);
    *(int *)(t + 0xde54) = *(int *)((char *)loop->first + 0x20);

    GoptListInit();
    LoptOptimizeBlocks(loop, fn, 0);
    LoptDeadStores(loop, 0);
    LoptUpdateLoopAltered(loop);
    GoptListTerm();

    GoptCheckLoop(loop);
    if (loop->flags_4c & 1)
        return;

    GoptCalcLoopDataFlow(loop, *(t + 0xde64));
    *(int *)(t + 0xde28) = *(int *)((char *)loop->first + 0x54);
    if (loop->field_1c)
        *(int *)(t + 0xde2c) = *(int *)((char *)loop->field_1c + 0x54);
    *(int *)(t + 0xde54) = *(int *)((char *)loop->first + 0x20);
    *(t + 0xde5a) = 1;

    for (tagBLOCK *b = loop->first; b != loop->last; b = *(tagBLOCK **)((char *)b + 4)) {
        if (!(*(int *)((char *)b + 0x18) & 0x2000000))
            GoptCodeMotionBlock(b, loop, fn);
    }
    *(t + 0xde5a) = 0;

    if (LoopIsSmall(loop))
        LoptOptimizeLoop(loop, fn);
}
