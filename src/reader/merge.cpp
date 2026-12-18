// Merging the pre-lists accumulated while reading a call.
#include "fleet/reader_s073.h"

// @ 0x101e20b0 open frame: the build reserves two stack words and delays pushing esi; the original reserves three and pushes it in the prologue
void RdrMergePrelists(tagTUPSTACK *s)
{
    tagTUPSTACK *p = s->prelist;
    Tuple *result = p->top;
    tagTUPSTACK *q = p->next;
    while (q) {
        tagTUPSTACK *next = q->next;
        result = RdrTupStackGen(q, result);
        RdrFreeTupStack(q);
        q = next;
    }
    p->next = 0;
    p->top = result;
}
