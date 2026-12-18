// Indirect-reference containment query used by the late SSA peepholes.
#include "ssa.h"

int __fastcall PpSsaIndir1Compatible2(Tuple *, Tuple *);

// @ 0x100722f0 open schedule: the original tests the two sizes in the opposite order and keeps 0xfff in esi; this compiler uses ebx, and places the counter blocks differently
int __fastcall PpSsaIndir1Covers2(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 0;
    int aoff = a->field_2c ? *(int *)((char *)a->field_2c + 0x28) : 0;
    int astart = a->field_38 + aoff;
    int boff = b->field_2c ? *(int *)((char *)b->field_2c + 0x28) : 0;
    int bstart = b->field_38 + boff;
    if (astart > bstart)
        return 0;
    int asize = a->type & 0xfff;
    int bsize = b->type & 0xfff;
    return astart + asize >= bstart + bsize;
}
