// Live-out bit vectors of a loop: OR in the vectors of exits out of the loop.
struct tagBV;
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

struct tagLOOP;
struct tagBLOCK;
struct Arc {
    Arc *next;                              // 0
    char pad_4[8];
    tagBLOCK *dest;                         // 0xc
};
struct tagBLOCK {
    char pad_0[0xc];
    Arc *arcs;                              // 0xc
    char pad_10[0x1c];
    tagBV *bv;                              // 0x2c
    char pad_30[0x7c];
    tagLOOP *loop;                          // 0xac
};
struct BlockNode {
    tagBLOCK *block;                        // 0
    BlockNode *next;                        // 4
};
struct tagLOOP {
    char pad_0[0x24];
    BlockNode *blocks;                      // 0x24
};

// @ 0x1015d0e0 open frame: the original reserves a 0xc frame and pushes esi in the prologue; ours uses two dummy pushes and shrink-wraps esi
void __fastcall GoptCalcLoopLiveOut(tagLOOP *loop, tagBV *out)
{
    SbvFreeList(out);
    BlockNode *n = loop->blocks;
    while (n) {
        tagBLOCK *blk = n->block;
        for (Arc *a = blk->arcs; a; a = a->next) {
            tagBLOCK *d = a->dest;
            if (d->loop != loop)
                SbvOr(out, d->bv);
        }
        n = n->next;
    }
}
