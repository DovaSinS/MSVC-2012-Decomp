// Free lists of the old allocator's small objects.
#include "color.h"

// @ 0x101b74f0 exact
tagDEFLIST *__fastcall ColGetNewDefList()
{
    tagDEFLIST *p = tls_ca0c;
    if (!p)
        return (tagDEFLIST *)getmem(8, 8);
    tls_ca0c = p->next;
    return p;
}

// @ 0x101b8fa0 exact
tagGLOBLIST *__fastcall GetGlobListNode()
{
    tagGLOBLIST *p = tls_ca10;
    if (!p)
        return (tagGLOBLIST *)getmem(8, 8);
    tls_ca10 = p->next;
    return p;
}

// @ 0x101b74c0 exact
tagCOBLOCKLIST *__fastcall ColGetNewBlockList()
{
    tagCOBLOCKLIST *p = tls_ca08;
    if (!p)
        return (tagCOBLOCKLIST *)getmem(8, 20);
    tls_ca08 = p->next;
    return p;
}

// @ 0x101b8fd0 exact
tagCOMPONENT *__fastcall GetNewComponent()
{
    tagCOMPONENT *p = tls_ca14;
    if (!p)
        return (tagCOMPONENT *)getmem(8, 12);
    tls_ca14 = p->next;
    p->field_4 = 0;
    return p;
}

// @ 0x101bae50 exact
tagSYM *__fastcall RemoveFromList(tagSYM *sym, tagSYM *list)
{
    tagSYM *prev = sym->prevList;
    if (!prev) {
        if (list == sym) {
            list = sym->nextList;
            if (list)
                list->prevList = 0;
        }
    } else {
        prev->nextList = sym->nextList;
        if (sym->nextList)
            sym->nextList->prevList = sym->prevList;
    }
    return list;
}

// @ 0x101b7430 exact
void __fastcall ColFreeDefLists(tagDEFLIST *list)
{
    tagDEFLIST *last = list;
    tagDEFLIST *p = last->next;
    while (p) {
        last = last->next;
        p = last->next;
    }
    last->next = tls_ca0c;
    tls_ca0c = list;
}

// @ 0x101b8f70 exact
void __fastcall FreeGlobList(tagGLOBLIST *list)
{
    tagGLOBLIST *last = list;
    tagGLOBLIST *p = last->next;
    while (p) {
        last = last->next;
        p = last->next;
    }
    last->next = tls_ca10;
    tls_ca10 = list;
}
