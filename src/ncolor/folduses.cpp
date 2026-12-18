// Folding a use into its reaching definition: the new register allocator's use-fold pass.
#include "fleet/tuple_s003.h"

struct tagBV { void *nodes; signed char width; };
enum tagMEMPOOL { MP_8 = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

struct NCOLUSE { NCOLUSE *next; unsigned position; };

struct tagNCOLREGION {
    int field_0;
    tagNCOLREGION *shorter;
    int field_8;
    tagNCOLREGION *longer;
    int field_10;
    int field_14;
    NCOLUSE *uses;
    int field_1c[4];
    unsigned start;
    unsigned end;
    int order;
};

struct FoldDef { FoldDef *next; int reg; };

struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    char pad_8[0xc];
    FoldDef *field_14;
    void *field_18;
    char pad_1c[8];
    unsigned field_24;
    tagBV *field_28;
};

struct tagNCOLLOAD { char bytes[0x54]; };

extern __declspec(thread) unsigned char tls_state[0x11400];
#define TLS_F64C(i) (*(void **)(tls_state + 0xf64c + (unsigned)(i) * 4))
#define TLS_F654(i) (*(tagBV **)(tls_state + 0xf654 + (unsigned)(i) * 4))

int NColMdIsFoldableDef(void *);
int NColUniqueReachingDef(tagNCOLLIFETIME *, tagNCOLLOAD *, int);
int NColMdNoFoldBenefit(void *, void *, unsigned, int);
int NColCheckForUncolored(void *, unsigned);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
void *FindDstSym(void *, unsigned);
void NColFoldAppearOnList(void *, void *, void *, void *);
void NColRemoveFromTupList(void **, unsigned);
void NColUpdateRegionFirstAppear(tagNCOLREGION *);
void NColInsertUse(void *, void *, void *);

// @ 0x100ca3b0 open other: only 415 of 646 bytes reproduced; the def-scan and fold epilogue blocks are missing, and the build spreads life/bv/region across different registers
int __fastcall NColTryFoldUses(tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    tagBV *bv = life->field_28;
    if (!bv) {
        bv = BvAllocPbv(MP_8);
        bv->width = 8;
        life->field_28 = bv;
    }
    if (life->field_14) {
        for (FoldDef *def = life->field_14; def; def = def->next) {
            if (NColMdIsFoldableDef(TLS_F64C(def->reg))) {
                Tuple *t = (Tuple *)life->field_24;
                t = (Tuple *)t->field_24;
                ++*(unsigned *)((char *)t + 0x40);
                return 1;
            }
        }
        if (bv->nodes == 0)
            return 0;
    }

    tagNCOLLOAD load = {};
    unsigned field4 = life->field_4;
    unsigned field24 = life->field_24;
    NCOLUSE *use = region->uses;
    if (!use)
        return 0;
    NCOLUSE *nextUse = use->next;
    unsigned pos = use->position;

    unsigned def = 0;
    int canFold = 0;
    if (!field24) {
        def = NColUniqueReachingDef(life, &load, 0);
        if (def && SbvTestBit(bv, def)) {
            tagBV *b1 = TLS_F654(def);
            tagBV *b2 = TLS_F654(pos);
            if (NColMdNoFoldBenefit(b1, b2, field4, 0) == 0x7fffffff) {
                for (NCOLUSE *nu = nextUse; nu; nu = nu->next) {
                    unsigned mask = (1u << ((field24 >> 12) & 0x1f)) & 0x1e;
                    if (NColCheckForUncolored((void *)field24, mask))
                        break;
                    if (!NColCanRecalc(life, pos))
                        break;
                    SbvSetBit(bv, pos);
                    break;
                }
                canFold = 1;
            }
        }
    } else {
        if (!SbvTestBit((tagBV *)field24, pos))
            canFold = 1;
    }

    if (canFold) {
        if (bv->nodes == 0)
            return 0;
        return 0;
    }

    if (!NColLoadCanBeRecalcd(life, &load, def))
        return 0;
    if (FindDstSym((void *)life->field_18, field4))
        return 0;
    void *reg = load.bytes;
    NColFoldAppearOnList((void *)life->field_18, (void *)((char *)life->field_18 + 0x30), reg, (void *)pos);
    NColRemoveFromTupList((void **)&region->field_1c[0], pos);
    NColRemoveFromTupList((void **)&region->uses, pos);
    NColUpdateRegionFirstAppear(region);
    return 0;
}
