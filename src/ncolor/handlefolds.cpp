// Handling the fold candidates of a lifetime.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/tuple_s003.h"

char *__fastcall getmem(unsigned pool, unsigned size);
unsigned char SbvTestBit(tagBV *, unsigned);

struct NCOLUSE {
    NCOLUSE *next;
    unsigned position;
};

// The region fields this function reads.
struct FoldRegion {
    FoldRegion *next;                               // 0x0
    FoldRegion *shorter;                            // 0x4
    int field_8;
    FoldRegion *longer;
    int field_10;
    FoldRegion *field_14;                           // 0x14
    unsigned flags;                                 // 0x18
    int field_1c;
    int field_20;
    NCOLUSE *uses;                                  // 0x24
    unsigned start;                                 // 0x28
    unsigned end;                                   // 0x2c
    int order;
};

struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    FoldRegion *regions;                            // 0x8
    int field_c;
    void *defUse;                                   // 0x10
    int field_14;
    int field_18;
    void *lastUse;                                  // 0x1c
    int field_20;
    unsigned flags;                                 // 0x24
    int field_28;
    FoldRegion *tree;                               // 0x2c
    int field_30;
    int field_34;
    unsigned extra;                                 // 0x38
    unsigned extra2;                                // 0x3c
    char pad[0x10];
    unsigned flags2;                                // 0x4c
};

void NColRemoveUse(tagNCOLLIFETIME *, unsigned);
void NColProcessCandidateRegion(tagNCOLLIFETIME *, unsigned, unsigned, unsigned, unsigned);

// @ 0x10199090 open other: not yet reproduced; walks a lifetime's regions, removing uses and making new candidate regions, with a cold allocation path
void NColHandleFolds(tagNCOLLIFETIME *life)
{
    FoldRegion *region = life->regions;
    unsigned changed = 0;
    while (region) {
        FoldRegion *first = region->field_14;
        unsigned position = region->start;
        if (!first || !(region->flags & 1)) {
            region = region->shorter;
            continue;
        }
        unsigned bit = (unsigned)first->field_14;
        if (!SbvTestBit((tagBV *)life->defUse, bit)) {
            tagBV *bv = tls_f654[bit];
            if (bv) {
                Tuple *t = *(Tuple **)((char *)bv + 0x30);
                if (t) {
                    while (t && *(unsigned char *)((char *)t + 0xc) != 1)
                        t = t->next;
                    if (t) {
                        unsigned idx = ((TupleType *)((char *)t + 0x24))->bits;
                        NColRemoveUse(life, (char *)tls_state + idx * 0x5c + 0x38 - (char *)0);
                    }
                }
            }
        }
        if (!changed) {
            if (region->end != changed) {
                changed = 1;
                FoldRegion *n = (FoldRegion *)getmem(8, 0x10);
                n->uses = 0;
                n->start = n->end = bit;
                region->uses = (NCOLUSE *)-1;
                region->field_20 = 0;
                NColProcessCandidateRegion(life, 0, 0, 0, 0);
                life->regions = (FoldRegion *)n;
                life->flags2 |= 0x100;
            }
        }
        region = region->shorter;
    }
}
