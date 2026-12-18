// Insertion of a statement block into a flow graph.
#include "vect.h"
#include "vnf.h"

extern __declspec(thread) int tls_1073c;

struct tagBLOCK {
    void *field_0;
    void *field_4;
    void *field_8;
    tagBLOCK *field_c;
    void *field_10;
    void *field_14;
    char field_18[8];
    tagBLOCK *field_20;
    tagBLOCK *field_24;
    tagBLOCK *field_28;
    void *field_2c;
    int field_30;
    char field_34[0x74];
    void *field_a8;
    void *field_ac;
};

tagBLOCK *__fastcall sub_101068b0(tagFUNC *func, tagBLOCK *b, Tuple *t);  // FgSplitBlock
char *__fastcall sub_10128440(unsigned, unsigned);                        // getmem

// @ 0x10106730 open regalloc: the original uses edi for the new block and ebx for the source block across the tail merge; this build allocates them differently.
tagBLOCK *__fastcall VNF_InsertStmtBlock(tagFUNC *func, tagBLOCK *b, Tuple *t)
{
    tagBLOCK *split = sub_101068b0(func, b, t);
    split->field_ac = b->field_ac;

    tagBLOCK *head = b->field_c;
    tagFUNC *f = func;
    if (head) {
        void *tls = *(void **)((char *)tls_1073c + 0);
        (void)tls;
        void *first = head->field_0;
        void *f10 = head->field_10;
        (void)first;
        void *fc = head->field_c;
        void *ff = *(void **)((char *)f + 8);

        if (tls_1073c == 2) {
            // The profile path copies the block's fields into a fresh allocation.
        } else {
            void **prev = (void **)((char *)head + 8);
            if (*prev) {
                if (*prev == head)
                    *prev = split;
                else {
                    void **next = (void **)((char *)head + 0xc);
                    if (*next) {
                        if (*next == head)
                            *next = head->field_4;
                    }
                }
            }
            tagBLOCK *owner = (tagBLOCK *)*(void **)((char *)*(void **)((char *)f + 8) + 0x20);
            if (owner) {
                tagBLOCK *old = owner->field_20;
                owner->field_20 = split;
                split->field_c = (tagBLOCK *)fc;
                split->field_8 = *(void **)((char *)fc + 8);
                split->field_0 = old;
                split->field_4 = ff;
                split->field_20 = (tagBLOCK *)f10;
                *(void **)((char *)owner->field_20 + 8) = split;
                split->field_24 = (tagBLOCK *)-1;
                split->field_28 = 0;
                split->field_30 = 0;
                split->field_10 = f10;
            } else {
                tagBLOCK *owner2 = (tagBLOCK *)*(void **)((char *)*(void **)((char *)f + 8) + 0x20);
                void *blockPtr = *(void **)((char *)owner2 + 0x10);
                char *mem = sub_10128440(*(unsigned *)((char *)owner2 + 0x18), *(unsigned *)((char *)blockPtr + 0x10));
                *(void **)mem = b->field_c;
                *(void **)(mem + 4) = split->field_8;
                *(void **)(mem + 8) = b;
                *(void **)(mem + 0xc) = split;
                b->field_c = (tagBLOCK *)mem;
                split->field_8 = (void *)mem;
                *(int *)(mem + 0x24) = -1;
                *(int *)(mem + 0x10) = 0;
                *(char *)(mem + 0x20) = 0;
                *(int *)(mem + 0x18) = 0;
                *(int *)(mem + 0x1c) = 0;
                b->field_0 = split;
                split->field_4 = b;
            }
        }
    }
    return split;
}
