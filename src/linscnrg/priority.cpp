// Spilling intervals and resizing the linear-scan priority queue.
#include "linscnrg.h"

// @ 0x10222ca0 exact
void __fastcall LsraSpillAtInterval(tagLSRAPRIQ *q, tagLSRAINTERVAL *a, tagLSRAPRIQ *q2)
{
    tagLSRAINTERVAL *cand = LsraPriQGetSpillCand(q);
    LsraPriQAdd(q, a);
    a->field_14 = cand->field_14;
    LsraSpillInterval(cand, a, q2);
}

// @ 0x10222c60 exact
void __fastcall LsraPriQResize(tagLSRAPRIQ *q)
{
    unsigned int capacity = q->capacity;
    capacity *= 2;
    char *grown = getmem(8, capacity * 4);
    q->capacity = capacity;
    memcpy(grown, q->arr, q->count * 4);
    q->arr = (tagLSRAINTERVAL **)grown;
}

// @ 0x10222be0 exact
tagLSRAINTERVAL *__fastcall LsraPriQGetSpillCand(tagLSRAPRIQ *q)
{
    if (q->count == 0)
        return 0;
    int best = (q->count + 1) / 2;
    for (int i = best + 1; i < q->count; ++i) {
        tagLSRAINTERVAL *v = q->arr[i];
        if (v->field_18 != 0 || v->field_0 == 0)
            continue;
        if (q->compare(q->arr, i, best) > 0)
            best = i;
    }
    tagLSRAINTERVAL *result = q->arr[best];
    q->arr[best] = q->arr[--q->count];
    LsraPriQUpHeap(q, best);
    return result;
}
