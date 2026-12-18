// Freeing the reader's stacks of temporary tuple lists.
#include "fleet/reader_s073.h"

// @ 0x101e1f10 open regalloc: the build keeps p->held in ecx for the FreeList argument, the original in eax
void RdrFreePostList(tagTUPSTACK *s)
{
    tagTUPSTACK *p = s->postlist;
    if (!p)
        return;
    do {
        tagTUPSTACK *next = p->next;
        tagLISTHOLDER *h = p->held;
        Tuple::FreeList(h->list);
        p->top = 0;
        p->held->list = 0;
        RdrFreeTupStack(p);
        p = next;
    } while (p);
    s->postlist = 0;
}

// @ 0x101e1f50 open regalloc: the build keeps p->held in ecx for the FreeList argument, the original in eax
void RdrFreePreList(tagTUPSTACK *s)
{
    tagTUPSTACK *p = s->prelist;
    if (!p)
        return;
    do {
        tagTUPSTACK *next = p->next;
        tagLISTHOLDER *h = p->held;
        Tuple::FreeList(h->list);
        p->top = 0;
        p->held->list = 0;
        RdrFreeTupStack(p);
        p = next;
    } while (p);
    s->prelist = 0;
}
