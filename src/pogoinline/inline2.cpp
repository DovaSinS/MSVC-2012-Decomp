// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"
#include <string.h>
#pragma intrinsic(memset)

// @ 0x10210ee0 exact
tagBLOCK *__fastcall PogoInlinePickFromWorklist(tagBLOCKLIST **list)
{
    tagBLOCKLIST *node = *list;
    if (node == 0)
        return 0;
    tagBLOCK *result = node->block;
    *list = node->next;
    node->next = g_103fa220;
    g_103fa220 = node;
    return result;
}

// @ 0x1020f6e0 open    regalloc: node is kept in esi by /O1 instead of ecx, and the memset epilogue differs
template <class T> T *__fastcall MscListNew(int size, T **freeList)
{
    T *p = 0;
    if (freeList && (p = *freeList) != 0) {
        *freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (T *)getmem(0x14, 0xc);
    }
    return p;
}

template tagBLOCKLIST *__fastcall MscListNew<tagBLOCKLIST>(int, tagBLOCKLIST **);

// @ 0x10211400 exact
void __fastcall PogoInlinePtInlTest(tagSYMBOL *sym)
{
    void *db = *(void **)((char *)sym->field_8 + 0x2f0);
    // The DLL's PogoDbLookupId takes the symbol id first and the database last.
    void *h = PogoDbLookupId(sym->id, 0xfffff, *(void **)db);
    if (h && !PogoDbReadPartialInlinees(h))
        SSSetEEAlwaysPartialInline(sym, 0);
}

// @ 0x10212010 open    regalloc: /O1 delays push esi and does not preserve ecx
void __fastcall PogoInlineUndoPartialInlinee(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = *(tagCALLGRAPHNODE **)((char *)sym + 0x58);
    node->flags &= 0xfffffeff;
    if (WpaBUPass) {
        tagPGD *pgd = node->pgd;
        tagPOGODATASET *ds = (tagPOGODATASET *)*(void **)((char *)pgd + 8);
        while (ds) {
            SbvFree((tagBV *)ds->field_40);
            ds->field_40 = 0;
            PogoInlineUndoPartialInlineDS(node, ds);
            ds = *(tagPOGODATASET **)((char *)ds);
        }
    }
}

// @ 0x10211fd0 open    regalloc: /O1 omits the dead push/pop ecx in the prologue/epilogue
void __fastcall PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    if (ds->field_44) {
        PogoPrepAddDataSet(node, ds, (tagPOGODATASET *)ds->field_44);
        tagPOGODATASET *child = (tagPOGODATASET *)ds->field_44;
        child->next_free = PogoDataSetsFreeList.value;
        PogoDataSetsFreeList.value = child;
        ds->field_44 = 0;
    }
    ds->field_20 = *(int *)((char *)node->pgd + 0x5c);
}
