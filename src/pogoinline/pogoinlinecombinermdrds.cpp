// PogoInlineCombineRmdrDS: combine the remainder data sets along one call path.
#include "fleet/pogoinline_s056.h"

struct tagCALLGRAPHEDGE;

// FbvNextEx walks a tagFBVNEXTPOS: fields at +0, +4, +8, +0xc, and the
// bit-vector at +0x10.
struct tagFBVNEXTPOS {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagBV *bv;
};
extern unsigned long __fastcall FbvNextEx(tagBV *bv, tagFBVNEXTPOS *pos);

// The shared header declares the size argument as unsigned int; the public
// name of the real function takes unsigned long, so declare that overload.
extern tagPOGODATASET *__fastcall PogoPrepAllocateDataSet(tagCALLGRAPHNODE *node, unsigned long n);
extern void __fastcall PogoPrepCombineDataSetsOnPath(tagCALLGRAPHNODE *node, unsigned int a, unsigned int b);
extern tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym);
extern tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *edge, unsigned id);

// @ 0x1020fb70 exact
void __fastcall PogoInlineCombineRmdrDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    if (node->pgd->num_callsites == 0) {
        node->pgd->num_callsites = (int)PogoPrepAllocateDataSet(node, (unsigned long)-1);
        ((tagPOGODATASET *)node->pgd->num_callsites)->field_8 = *(unsigned *)((char *)node + 0xc7);
    }
    PogoPrepAddDataSet(node, (tagPOGODATASET *)node->pgd->num_callsites, ds);

    struct { int field_0; tagFBVNEXTPOS pos; } iter;
    tagBV *bv = ds->field_44;
    for (;; bv = 0) {
        unsigned bit = FbvNextEx(bv, &iter.pos);
        if (bit == (unsigned)-1)
            break;
        tagCALLGRAPHNODE *callee = (int)bit - 1 >= 0 && (unsigned)(bit - 1) < (unsigned)node->pgd->num_entries
            ? ((tagCALLGRAPHNODE **)node->pgd->field_38)[bit - 1] : 0;
        if (callee) {
            tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, (tagSYMBOL *)callee);
            if (edge) {
                tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, bit);
                if (site && (int)site->count != -1)
                    PogoPrepCombineDataSetsOnPath((tagCALLGRAPHNODE *)callee->sym,
                        *(unsigned *)((char *)node + 0xc7) + (int)site->count,
                        ds->field_8 + (int)site->count);
            }
        }
    }
}
