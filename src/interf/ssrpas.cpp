// interf.obj: append the PAS of every symbol in an SSR tree.
#include "internal.h"

struct tagSSRTREE;
struct tagSYMBOL;
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *bv);
void SbvFree(tagBV *bv);
unsigned char SbvTestBit(tagBV *bv, unsigned long sym);
unsigned SSGetPASIndex(tagSYMBOL *sym);

struct SsrEntry { char pad_0[4]; tagSYMBOL *sym; };
struct SsrLink { SsrLink *next; SsrEntry *entry; };

// @ 0x101a3780 forced 0,4,1,3,2,5
int __fastcall ItfAppendPasFromSsrTree(tagSSRTREE *tree, tagSYM *sym, Tuple *t,
                                       Tuple *(__fastcall *fn)(Tuple *, unsigned))
{
    int found = 0;
    tagBV *bv = BvAllocPbv(tagMEMPOOL_8);
    *(unsigned char *)((char *)bv + 4) = 8;
    SsrTreePopulateBvSyms(tree, bv);
    for (SsrLink *link = (SsrLink *)sym->field_38; link; link = link->next) {
        tagSYMBOL *s = link->entry->sym;
        if (SbvTestBit(bv, *(unsigned *)((char *)s + 0x28))) {
            found = 1;
            fn(t, SSGetPASIndex(s));
        }
    }
    SbvFree(bv);
    return found;
}
