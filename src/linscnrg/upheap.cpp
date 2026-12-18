struct tagLSRAPRIQ {
    void **items;
    int count;
    int field_8;
    int (*compare)(void **items, int a, int b);
};

// Moves an entry of a binary heap up until its parent is smaller.
// @ 0x10196a60 exact
void LsraPriQUpHeap(tagLSRAPRIQ *queue, int i)
{
    while (i) {
        int parent = (i - 1) / 2;
        if (queue->compare(queue->items, parent, i) < 0)
            break;
        void *item = queue->items[parent];
        queue->items[parent] = queue->items[i];
        queue->items[i] = item;
        i = parent;
    }
}
