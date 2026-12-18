#include "decls.h"

// @ 0x100dcea0 open  layout: the profile keeps the inner test at the loop top and all callee-saved pushes in the prologue; /O1 rotates the loop and sinks the ebx/esi saves into the loop entry block
int __fastcall LurInvariantLeaf(tagLOOP *loop, Tuple *t, Tuple *skip, int n)
{
    (void)n;
    Tuple *end = (Tuple *)loop->latch->field_0;
    tagBLOCK *b = loop->header;
    if ((void *)b == (void *)end)
        return 0;
    do {
        for (Tuple *x = b->field_1c->next; x != b->field_20; x = x->next) {
            if ((x->flags & 1) && x != skip && x->opcode != 0x529) {
                for (Tuple *y = x->dst; y; y = y->next) {
                    if (ItfPartialInterf(y, t))
                        return 0;
                }
            }
        }
        b = (tagBLOCK *)b->field_0;
    } while ((void *)b != (void *)end);
    return 1;
}
