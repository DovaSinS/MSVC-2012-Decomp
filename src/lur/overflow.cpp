// Overflow check for induction variables.
#include "lur.h"

// @ 0x101a3c80 open  other: needs the exact flag/symbol layout and the large cold block order
bool __fastcall LurIVMayOverflow(tagLOOP *loop, unsigned char flags, Tuple *a, Tuple *b, Tuple *c)
{
    if (c->kind != 7 || (c->type.bits & 0xfff) != 4)
        return false;
    int step = c->field_28;
    int limit = c->field_2c;
    int lo = 0, hi = 0;
    if (b && b->kind == 7) {
        hi = 1;
        lo = b->field_28;
    }
    if (a && a->kind == 7)
        lo = a->field_28;
    if (step == 1) {
        if ((loop->flags_4c & 2) == 0)
            return false;
        if (flags == 3)
            return false;
    }
    if (step == -1) {
        if ((loop->flags_4c & 2) == 0)
            return false;
        if (flags == 4)
            return true;
        if (flags == 6)
            return true;
    }
    if (step > 0) {
        if (hi && lo && c->field_28 > 0 && limit >= (int)(step > 0 ? 1 : 0))
            return true;
    }
    if (step < 0) {
        if (hi && lo && limit - c->field_28 >= (unsigned)(-(__int64)step))
            return true;
    }
    return flags == 3 || flags == 4 || flags == 5 || flags == 6;
}
