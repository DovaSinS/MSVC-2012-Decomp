// Inlining state and the list of real entry blocks.
#include "ptinl.h"

// @ 0x101e0be0 exact
void BottomUpInformation::set_ipPtlInlineeNoReturn(bool on)
{
    if (CanWriteRealValue())
        flags_39 |= 0x10;
}

// @ 0x101e0ba0 open regalloc: the original keeps the search key in edi and the entry pointer in ecx, the build swaps them
int __fastcall PtInlFindInRealEntryList(tagBLOCKLIST *entry, tagBLOCKLIST **list)
{
    tagBLOCKLIST *p = *list;
    if (p->key == entry->key) {
        entry->field_8 = p->field_8;
        *list = p->next;
        return 1;
    }
    tagBLOCKLIST *next = p->next;
    while (next->key != entry->key) {
        p = next;
        next = p->next;
        if (!next)
            return 0;
    }
    entry->field_8 = next->field_8;
    p->next = next->next;
    return 1;
}
