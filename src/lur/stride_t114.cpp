// Reduction-use checks in the loop unroller, lur.obj.
#include "lur.h"

int __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);

// @ 0x101a2fa0 open  schedule: the prologue and the guard's stack slot differ from the original
int __fastcall LurReductionOnlyInStride(tagLOOP *loop, Tuple *t, tagSYM *sym)
{
    tagBLOCK *volatile first = *(tagBLOCK **)((char *)loop->latch + 0);
    tagBLOCK *block = loop->header;
    if (block == first)
        return 1;
    for (;;) {
        Tuple *p = block->field_1c->next;
        while (p != block->field_20) {
            if ((p->flags & 1) && p->opcode != 0x529) {
                for (Tuple *s = p->src; s; s = s->next) {
                    if (s->kind == 2) {
                        if (LurSymsEqual(s->sym, sym) && p != t)
                            return 0;
                        break;
                    }
                }
            }
            p = p->next;
        }
        block = *(tagBLOCK **)((char *)block + 0);
        if (block == first)
            return 1;
    }
}
