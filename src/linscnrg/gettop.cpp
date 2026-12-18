struct tagLSRAINTERVAL;
struct tagLSRAPRIQ {
    tagLSRAINTERVAL **items;
    int count;
};
void LsraPriQDownHeap(tagLSRAPRIQ *q, int index);

// Takes the interval at the top off the heap, or 0 when the queue is empty.
// @ 0x1009cce0 exact
tagLSRAINTERVAL *LsraPriQGetTop(tagLSRAPRIQ *q)
{
    if (q->count) {
        tagLSRAINTERVAL *top = q->items[0];
        q->items[0] = q->items[--q->count];
        LsraPriQDownHeap(q, 0);
        return top;
    }
    return 0;
}
