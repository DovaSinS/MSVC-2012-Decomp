#include "invasion.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *next; };
    signed char pool;
};
extern __declspec(thread) tagBV *tls_5c8[];
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
tagRICHTYPE *ECGInvasionAnalysisGetTypeClosure(tagRICHTYPE *, tagBV *, int);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x10136800 open 80% frame: ebx is saved only after DoTypeOptimizations succeeds rather than on entry
void ECGInitializeBeforeWpaPrePass()
{
    if (!TypeSystem::DoTypeOptimizations())
        return;
    g_103e728c = NewSet(AnalysisPool);
    g_103e7290 = NewSet(AnalysisPool);
    g_103e7294 = NewSet(AnalysisPool);
    g_103e729c = NewSet(AnalysisPool);
    g_103e72a4 = NewSet(AnalysisPool);
    TypeSystem::ComputeTypeDerivedSizes();
}

// @ 0x10053610 open 86% frame: reserves one word for set rather than two words in the original prologue
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *type, tagBV *types, int flags)
{
    tagBV *set = NewSet(GraphPool);
    tagRICHTYPE *result = ECGInvasionAnalysisGetTypeClosure(type, set, flags);
    SbvOr(types, set);
    SbvFreeList(set);
    tagBV **freeList = &tls_5c8[set->pool];
    set->next = *freeList;
    *freeList = set;
    return result;
}

// @ 0x100533d0 open 79% other: the sparse walk rechecks the node after the loop instead of returning directly on exhaustion
int EgressFilterFunction(tagSYMBOL *symbol, tagRICHTYPE *)
{
    unsigned long bit = symbol->id;
    unsigned long first = bit & ~63UL;
    tagSBV *p = g_103e728c->head;
    while (p && p->firstBit < first)
        p = p->next;
    if (!p || p->firstBit != first)
        return 0;
    return (p->bits & BIT_masks[bit & 63]) != 0;
}
