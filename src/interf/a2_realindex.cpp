// Small interf.obj helpers that walk a tuple's source and destination operand lists.
#include "internal.h"

unsigned __fastcall ItfGetRealIndex(unsigned index);

// @ 0x10049b90 forced 0,1,5,2,4,6,10,11,12,7,9,3,8
void __fastcall ItfChangeToRealIndex(Tuple *t)
{
    if (t->flags & TUPLE_IS_INSTR) {
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->kind == 6)
                s->field_28 = ItfGetRealIndex(s->field_28);
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind == 6)
                d->field_28 = ItfGetRealIndex(d->field_28);
        }
    }
}
