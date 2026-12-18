// Folding away a region and reinserting its uses.
#include "recon_common.h"
#include "fleet/tuple_s003.h"

struct FoldTuple {
    char pad[0x30];
    void *field_30;
};
struct FoldSym {
    char pad[0x30];
    void *field_30;
};
struct InsertState {
    char pad[0x3c];
    unsigned field_3c;
};
struct UseRec {
    UseRec *next;
    void *field_4;
    void *def;
};

Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **, unsigned);
void NColInsertUse(Tuple *, Tuple *);

// @ 0x1009aa20 open other: the two tuple-list removals and the use reinsertion need the exact order and the insert-use signature before the register choices settle
void NColFoldAwayRegion(tagNCOLREGION *region, tagNCOLLIFETIME *life, Tuple *tup)
{
    region->field_0 |= 1;
    life->field_4c |= 1;
    FoldTuple *last = (FoldTuple *)((char *)tup + 0x30);
    FoldTuple *first = last;
    unsigned defPos = 0;
    while (last) {
        if (last->field_30 && *(unsigned char *)last->field_30 == 2) {
            defPos = *(unsigned *)((char *)last->field_30 + 0x24);
            break;
        }
        last = (FoldTuple *)((FoldTuple *)last)->field_30;
    }
    while (first) {
        if (first->field_30 && *(unsigned char *)first->field_30 == 1)
            break;
        first = (FoldTuple *)((FoldTuple *)first)->field_30;
    }
    UseRec *use = (UseRec *)region->field_8;
    if (use && use->def) {
        tagBV **bvTable = (tagBV **)((char *)tls_state + 0xf654);
        tagSYM *sym = (tagSYM *)bvTable[(unsigned)(unsigned long)((FoldSym *)use->field_4)->field_30];
        Tuple *appear = NColFindAppearOnList(tup, sym);
        NColMdFoldDef((Tuple *)use->def, appear, tup);
        NColRemoveFromTupList((tagNCOLTUPNUMLIST **)((char *)life + 0x18), (unsigned)region);
        NColRemoveFromTupList((tagNCOLTUPNUMLIST **)((char *)life + 0x1c), (unsigned)region);
        if (!defPos) {
            for (Tuple *u = (Tuple *)use->def; u; u = u->src) {
                if (u->kind == 1) {
                    InsertState *st = (InsertState *)((char *)tls_state + 0xf640);
                    NColInsertUse(u, (Tuple *)st->field_3c);
                }
            }
        } else {
            InsertState *st = (InsertState *)((char *)tls_state + 0xf640);
            st->field_3c++;
        }
    }
    if (!use)
        region->field_8 = 0;
}
