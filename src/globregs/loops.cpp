// Loop and liveness helpers of the global-register pass.
#include "internal.h"

struct tagLOOP {
    int field_0;
    int field_4;
    unsigned char byte_8;
    tagLOOP *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    tagBV *field_38;
    tagLOOP *field_3c;
};

// @ 0x101c3a20 open regalloc: the original keeps the symbol list head in esi and the loop in edi; the build chooses the reverse
void GrgUpdateLoopRefs(tagLOOP *loop, tagSYM *sym)
{
    if (!sym->field_38 || sym->byte_8 == 0xd)
        return;
    for (tagSYM *s = sym; s; s = s->field_c) {
        tagSYM *inner = s->field_3c;
        if (inner) {
            SbvSetBit(inner->field_38, (unsigned long long)*(unsigned int *)inner->field_38);
        }
        SbvSetBit(loop->field_38, (unsigned long long)*(unsigned int *)s->field_38);
    }
}
