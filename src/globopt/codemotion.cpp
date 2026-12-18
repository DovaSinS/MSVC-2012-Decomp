// Moving invariant instructions out of a loop block.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;

struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *first;
    tagBLOCK *last;
    char pad_1c[0x94];
};

void SbvCopy(void *dst, void *src);
void SbvAnd(void *dst, void *src);
unsigned char LoptBlockDominatesAllExits(tagBLOCK *blk, tagLOOP *loop);
Tuple *GoptInvariantCodeMotion(tagBLOCK *blk, int dominates);
void GoptUpdateAvail(Tuple *t, int kind);
Tuple *FindNextOp(Tuple *t);

// @ 0x1015c650 open other: the original keeps the dominator result and end marker in registers and merges the two bit-vector copy loops; this build stores them in its frame and keeps the loops apart
void __fastcall GoptCodeMotionBlock(tagBLOCK *blk, tagLOOP *loop, tagFUNC *fn)
{
    if (loop->first == blk)
        return;

    tagBLOCK *p = *(tagBLOCK **)((char *)blk + 4);
    p = p ? (tagBLOCK *)*(void **)((char *)p + 8) : 0;
    if (p && !(blk->field_18 && *(int *)blk->field_18 & 0x100000)) {
        SbvCopy(blk->field_3c, (void *)((char *)p + 0x60));
    } else {
        while (p) {
            SbvAnd(blk->field_3c, (void *)((char *)p + 0x60));
            p = *(tagBLOCK **)((char *)p + 4);
            p = p ? (tagBLOCK *)*(void **)((char *)p + 8) : 0;
        }
    }

    *(void **)(tls + 0xde08) = *(void **)((char *)blk + 0x60);
    SbvCopy(blk->field_3c, (void *)((char *)blk + 0x60));

    char dominates = LoptBlockDominatesAllExits(blk, loop);
    Tuple *end = *(Tuple **)((char *)blk + 0x20);
    Tuple *t = (*(Tuple **)((char *)blk + 0x1c))->next;
    char changed = 0;
    while (t != end) {
        if (t->flags & TUPLE_IS_INSTR) {
            tls[0xdcbc] = (unsigned char)t->line;
            tls[0xdcbd] = (unsigned char)(t->line >> 8);
            if (t->line) {
                int v = t->line + *(int *)((char *)fn + 0x48);
                *(int *)(tls + 0xdcb0) = v;
            }
            if (t->kind == 0xc)
                changed = 1;
        }
        *(Tuple **)(tls + 0xde40) = t;
        Tuple *r = GoptInvariantCodeMotion(blk, dominates);
        if (r) {
            GoptUpdateAvail(r, changed);
            if (*(Tuple **)(tls + 0xde40) == end)
                break;
            t = FindNextOp(t);
            if (!t)
                break;
        } else {
            t = t->next;
        }
    }
}
