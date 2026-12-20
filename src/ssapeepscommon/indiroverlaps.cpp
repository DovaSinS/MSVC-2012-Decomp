// Indirect-reference overlap query used by the late SSA peepholes.
#include "ssa.h"

int __fastcall PpSsaIndir1Compatible2(Tuple *, Tuple *);

// @ 0x1019ab30 open 92% regalloc: the original keeps the first tuple in esi and the second in edi; this compiler keeps them in edi and ebx and needs a third callee-saved register
int __fastcall PpSsaIndir1Overlaps2(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 1;
    int astart = a->field_38 + (a->field_2c ? *(int *)((char *)a->field_2c + 0x28) : 0);
    int bstart = b->field_38 + (b->field_2c ? *(int *)((char *)b->field_2c + 0x28) : 0);
    if (astart < bstart) {
        if (astart + (a->type & 0xfff) > bstart)
            return 1;
        return 0;
    }
    if (bstart + (b->type & 0xfff) > astart)
        return 1;
    return 0;
}
