// Indirect-reference overlap query used by the late SSA peepholes.
#include "ssa.h"

int __fastcall PpSsaIndir1Compatible2(Tuple *, Tuple *);

// @ 0x1019ab30 open regalloc: the original keeps the first tuple in esi and the second in edi; this compiler keeps them in edi and ebx and needs a third callee-saved register
int __fastcall PpSsaIndir1Overlaps2(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 1;
    int aoff = 0;
    if (a->field_2c)
        aoff = *(int *)((char *)a->field_2c + 0x28);
    int astart = a->field_38 + aoff;
    int boff = 0;
    if (b->field_2c)
        boff = *(int *)((char *)b->field_2c + 0x28);
    int bstart = b->field_38 + boff;
    if (astart < bstart) {
        if (astart + (a->type & 0xfff) > bstart)
            return 1;
        return 0;
    }
    if (bstart + (b->type & 0xfff) > astart)
        return 1;
    return 0;
}
