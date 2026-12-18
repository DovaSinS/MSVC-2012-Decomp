// build: /Ob1
#include "flowblocks.h"

extern __declspec(thread) unsigned long tls_dc50;
extern __declspec(thread) unsigned char tls_de62;
extern __declspec(thread) unsigned char tls_de64;
void GdfRemoveDeadStores(tagBLOCK *, tagBLOCK *);
void GoptConstantFoldCompareBlk(tagBLOCK *, tagFUNC *, int);
void GoptRehashLexicalHelper(Tuple *, unsigned char, unsigned char, unsigned char, unsigned char);

enum tagMEMPOOL { POOL_LOOP = 9 };
struct tagBV {
    int field_0;
    unsigned char pool;
};
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
};
struct tagLOOP {
    char field_0[0x24];
    LoopBlock *blocks;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);

// @ 0x1009c250 exact
int GoptFuncIsHuge()
{
    return tls_dc50 >= 10000;
}

// @ 0x101119c0 open frame: the build saves esi only after the size check and omits the original push/pop ecx
void GoptQuickConstantFoldCompare(tagFUNC *func)
{
    if (!GoptFuncIsHuge())
        for (tagBLOCK *block = func->graph->last; block; block = block->prev)
            GoptConstantFoldCompareBlk(block, func, 0);
}

// @ 0x1009cb80 open schedule: the build restores esi before clearing both TLS flags instead of after them
void GoptDeadStores(tagFUNC *func)
{
    tagBLOCK *first = func->graph->first;
    tagBLOCK *last = func->graph->last;
    tls_de64 = 0;
    tls_de62 = 0;
    GdfRemoveDeadStores(first, last);
}

// @ 0x1015b900 open frame: only the push/pop ecx reserving one stack word is missing
tagBV *GoptCountLoopAvailOut(tagLOOP *loop)
{
    tagBV *result = BvAllocPbv(POOL_LOOP);
    result->pool = POOL_LOOP;
    for (LoopBlock *p = loop->blocks; p; p = p->next)
        SbvOr(result, p->block->availOut);
    return result;
}

// Save the successor before rehashing an instruction.
// @ 0x1015b940 open frame: the build saves and restores esi inside the nonempty block path
void GoptRehashLexicalBlock(tagBLOCK *block, unsigned char, unsigned char)
{
    Tuple *end = block->last;
    for (Tuple *t = block->marker->next; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR)
            GoptRehashLexicalHelper(t, 1, 0, 0, 0);
        t = next;
    }
}

// @ 0x10158300 open frame: the build saves esi after the empty-range check and omits the extra stack word
void GoptRehashLexicalRange(Tuple *first, Tuple *last, unsigned char, unsigned char)
{
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR)
            GoptRehashLexicalHelper(t, 1, 0, 0, 0);
        t = next;
    }
}
