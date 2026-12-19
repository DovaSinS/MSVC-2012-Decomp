// Tests on the shape of a loop, and finding the block a loop ends at.
struct tagBV;

struct tagBLOCK {
    int field_0;
    int field_4;
    void *field_8;
    char pad_c[0x90];
    tagBV *field_9c;
    char pad_a0[0x18];
    tagBV *field_b8;
};

struct tagLoopEdge {
    tagBLOCK *block;
    tagLoopEdge *next;
};

struct tagLOOP {
    int field_0, field_4, field_8, field_c;
    void *field_10;
    tagBLOCK *header;
    void *field_18;
    tagBLOCK *field_1c;
    int field_20;
    tagLoopEdge *edges;
};

// A tuple-like node in the chain hanging off a block's field_8.
struct ChainNode {
    int field_0;
    ChainNode *next;
    void *field_8;
};

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);
int FgOutArcCount(tagBLOCK *block);
int FgInArcCount(tagBLOCK *block);
unsigned char FbvTestBit(tagBV *bits, unsigned long bit);

unsigned char LoptHasContinue(tagLOOP *loop);

// @ 0x1015cc90 open  schedule: the compiler hoists the bits load above the empty-edges test and sends a failed bit test to a cold return block; the original loads bits after the test and returns 0 inline
unsigned char LoptBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop)
{
    tagBV *bits = block->field_b8;
    tagLoopEdge *e = loop->edges;
    if (!e)
        return 0;
    for (; e; e = e->next) {
        if (!FbvTestBit(e->block->field_9c, (unsigned long)bits))
            return 0;
    }
    return 1;
}
