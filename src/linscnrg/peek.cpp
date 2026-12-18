struct tagLSRAINTERVAL;
struct tagLSRAPRIQ {
    tagLSRAINTERVAL **items;
    int count;
};

// The interval at the top of the heap, or 0 when the queue is empty.
// @ 0x1009e400 exact
tagLSRAINTERVAL *LsraPriQPeekTop(tagLSRAPRIQ *q)
{
    if (q->count)
        return q->items[0];
    return 0;
}
