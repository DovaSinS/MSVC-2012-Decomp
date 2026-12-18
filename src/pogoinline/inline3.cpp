// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// @ 0x10210a00 open    regalloc: /O1 puts the count in edx and index in ecx, the original has them swapped    regalloc: /O1 keeps the index in ecx and the count in edx, opposite of the original
unsigned __fastcall PogoInlineFoldableNum(tagCALLGRAPHNODE *node, short a, short b)
{
    int aa = a;
    int bb = b;
    tagPGD *pgd = node->pgd;
    unsigned long i = 0;
    unsigned long n = (unsigned long)pgd->field_2c;
    if (n > 0) {
        int *p = pgd->field_30;
        do {
            if (p[0] == aa && p[1] == bb)
                return i;
            ++i;
            p += 2;
        } while (i < n);
    }
    return (unsigned)-1;
}

// @ 0x1020f770 open    schedule: /O1 loads weight_hi into eax and shares the return blocks, the original compares memory and keeps three separate returns
int __fastcall PogoInlineBadRmdrBlock(tagBLOCK *b)
{
    if (b->weight_hi < 0)
        return 0;
    if (b->weight_hi > 0)
        return 1;
    if (b->weight_lo > 0)
        return 1;
    tagFUNC *f = (tagFUNC *)b->field_24;
    void *e = *(void **)((char *)f + 8);
    if (e == 0)
        return 0;
    if (*(int *)((char *)f + 0x18) == 0) {
        if (*(unsigned short *)((char *)e + 0x16) & 0x800)
            return 1;
    }
    if (*(int *)((char *)f + 0x18) == 2) {
        if (*(unsigned char *)((char *)e + 0x24) & 1)
            return 1;
    }
    return 0;
}

// @ 0x10211440 exact
tagPGDPARTIALINLINEESRECORD *__fastcall PogoInlineReadPartialInlinee(tagSYMBOL *sym, unsigned long id)
{
    unsigned long wanted = id;
    void *db = *(void **)((char *)sym->field_8 + 0x2f0);
    void *h = PogoDbLookupId(sym->id, 0xfffff, *(void **)db);
    void *p = PogoDbReadPartialInlinees(h);
    while (p && *(unsigned long *)((char *)p + 4) != wanted)
        p = PogoDbReadPartialInlinees(0);
    return (tagPGDPARTIALINLINEESRECORD *)p;
}
