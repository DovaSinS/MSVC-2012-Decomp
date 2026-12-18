// Comparing the value sets recorded for two block ranges.
#include "internal.h"

unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);

struct tagBLOCK {
    char pad_0[0x48];
    tagBV *field_48;
    tagBV *field_4c;
    char pad_50[0x68];
    int field_b8;
};
struct tagPASRDLIST {
    char pad_0[8];
    tagBV *field_8;
    tagBLOCK *field_c;
};

// @ 0x100d3790 open frame: the original reserves a dead 4-byte slot and saves ebx in the prologue (push ecx/push ebx before push esi); this build shrink-wraps ebx into the flag path. It also shares the return-1 epilogue where the original duplicates it, and places the second And block after the return-0 block (profile layout)
int __fastcall ItfSameValue(tagPASRDLIST *rec, tagBLOCK *block, tagBV *bv, int flag)
{
    tagBLOCK *blk = rec->field_c;
    if (blk && SbvCmp(bv, rec->field_8)) {
        if (blk == block)
            return 1;
        if (!flag)
            return 0;
        tagBV *x = SbvCreateFrom(bv);
        tagBV *y = SbvCreateFrom(bv);
        int same;
        if (blk->field_b8 < block->field_b8) {
            SbvAnd(x, blk->field_4c);
            SbvAnd(y, block->field_48);
        } else {
            SbvAnd(x, blk->field_48);
            SbvAnd(y, block->field_4c);
        }
        same = SbvCmp(x, y);
        SbvFree(x);
        SbvFree(y);
        return same;
    }
    return 0;
}
