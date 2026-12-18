// Operations on basic blocks and block bit vectors.
#include "color.h"

// The nodes of a symbol's "single block lives" list.
struct SymLife {
    SymLife *next;                                      // 0x00
    char pad[0x14];
    unsigned flags;                                     // 0x18
    tagSYM *list;                                       // 0x1c
    char pad2[0x28];
    tagBV *bv;                                          // 0x48
};

// Insert split points in all single-block lives of a symbol.
// @ 0x101b8f30 open layout: loop condition checked at top via jmp, not bottom.
void __fastcall ForceSingleBlockLives(tagSYM *sym)
{
    SymLife *p = (SymLife *)sym->symList;
    for (;;) {
        if (SbvTestBit(p->bv, sym->globalRegno)) {
            tagSYM *q = p->list;
            Tuple *t = q->def;
            if (t->kind == 0x1a)
                ColMakeSplitPointOne(t, sym->globalRegno);
        }
        p->flags |= 0x40000;
        if (p == (SymLife *)sym->symListEnd)
            break;
        p = p->next;
    }
}

// @ 0x101b85b0 exact
void __fastcall CreateBlockBvs(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        block->bv50 = SbvCreateFrom(block->bv48);
        tagBV *bv = BvAllocPbv((tagMEMPOOL)1);
        ((unsigned char *)bv)[4] = 1;
        block->bv40 = bv;
        bv = BvAllocPbv((tagMEMPOOL)1);
        ((unsigned char *)bv)[4] = 1;
        block->bv44 = bv;
        bv = BvAllocPbv((tagMEMPOOL)9);
        ((unsigned char *)bv)[4] = 9;
        block->bv54 = bv;
        tls_ca18++;
    }
}
