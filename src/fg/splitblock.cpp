// Splitting a basic block at a tuple.
#include "flowblocks.h"

extern void *__fastcall Tuple__operator_new(unsigned size, int pool);
extern void *__fastcall getmem(unsigned size, unsigned count);
extern tagBLOCK *__fastcall GrAddNode(void *graph);
extern void __fastcall PogoFgSplitBlock(tagBLOCK *a, tagBLOCK *b, Tuple *t);
extern __declspec(thread) unsigned long tls_index;
extern const void *BlockTupleVtable;
extern void *memset(void *, int, unsigned);

// @ 0x101068b0 open other: the build merges the two node-allocation paths and the cold Pogo hook is reached directly; the original keeps [ebp-8]/[ebp-4] and two separate allocation blocks
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *at)
{
    Tuple *marker = (Tuple *)Tuple__operator_new(0x34, 0);
    if (!marker)
        return nullptr;

    marker->kind = 0x19;
    marker->vtable = (void *)&BlockTupleVtable;
    marker->field_22 = 0;
    marker->opcode = 0x591;
    void *after = *(void **)((char *)at + 0x18);
    *(void **)((char *)marker + 0x18) = after;
    *(void **)((char *)at + 0x18) = marker;
    *(void **)((char *)marker + 4) = at;
    *(void **)((char *)after + 4) = marker;

    void *graph = *(void **)((char *)func + 8);
    Tuple *listHead = *(Tuple **)((char *)block + 0x20);
    Tuple *first = *(Tuple **)block;

    tagBLOCK *split = nullptr;
    if (!first) {
        split = GrAddNode(graph);
    } else if (*(tagBLOCK **)((char *)graph + 0x1c)) {
        split = (tagBLOCK *)getmem(*(unsigned *)((char *)graph + 0x14), *(unsigned *)((char *)graph + 0x10));
        *(Tuple **)split = first;
        *(Tuple **)((char *)split + 4) = first->next;
        if (first->next)
            *(void **)(first->next) = split;
    } else {
        split = (tagBLOCK *)getmem(*(unsigned *)((char *)graph + 0x14), *(unsigned *)((char *)graph + 0x10));
        memset(split, 0, *(unsigned *)((char *)graph + 0x14));
        *(Tuple **)split = first;
        *(Tuple **)((char *)graph + 0x1c) = first;
    }

    *(Tuple **)((char *)split + 0x20) = listHead;
    *(int *)((char *)split + 0x1c) = (int)marker;
    *(int *)((char *)split + 0xb8) = -1;
    *(short *)((char *)split + 0xbe) = 0;
    *(short *)((char *)split + 0xc0) = -1;
    *(void **)((char *)marker + 0x28) = split;

    if (*(Tuple **)((char *)split + 4))
        *(void **)(*(Tuple **)((char *)split + 4) + 0x20) = marker;

    short f = *(short *)((char *)block + 0xbe);
    *(short *)((char *)split + 0xbe) = f;
    f = *(short *)((char *)block + 0xc0);
    *(short *)((char *)split + 0xc0) = f;

    extern __declspec(thread) int tls_1073c;
    if (at->kind != 0x1a && tls_1073c == 2 && *(char *)((char *)block + 0xbc) != 0)
        PogoFgSplitBlock(block, split, at);
    return split;
}
