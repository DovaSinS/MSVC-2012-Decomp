#include "decls.h"

// @ 0x10088b20 open  layout: the original keeps the loop bound test at the top and shares a separate advance block, while this build rotates it to the bottom and fuses the increment with the test; the register choices differ too
void __fastcall LurObtainSecondaryIvs(tagLOOP *loop)
{
    tagBLOCK *header = loop->header;
    Tuple *t = header->field_1c->next;
    for (;;) {
        if (t == header->field_20)
            break;
        if (t->opcode == 0x529) {
            tagLUR *lur = loop->lur;
            if (!lur || (lur->field_48 && t->dst->field_24 != *(int *)((char *)lur->field_48 + 0x24))) {
                tagBLOCK *b = header;
                if (b->field_1c->next == b->field_20) {
                    b = (tagBLOCK *)b->field_0;
                    if (b != (tagBLOCK *)loop->latch->field_0) {
                        *(unsigned char *)((char *)loop->latch + 0x24) = 0;
                        return;
                    }
                }
                LurClassifySecondaryLinearCycle(loop, t);
            }
        }
        t = t->next;
    }
}
