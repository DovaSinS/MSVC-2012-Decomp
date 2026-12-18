// Whether an expression is too expensive to inline.
#include "fleet/tuple_s012.h"

// @ 0x100b98b0 layout
int __fastcall ExpressionIsTooExpensive(Tuple *t)
{
    Tuple *v = (Tuple *)t->field_24;
    Tuple *p = v->prev;
    if (p->kind == 0xe)
        return 1;
    for (Tuple *iter = p->src; iter; iter = iter->next) {
        if (((1 << iter->kind) & 6) != 0) {
            Tuple *inner = (Tuple *)iter->field_24;
            if (inner->prev && ExpressionIsTooExpensive(iter))
                return 1;
        }
    }
    return 0;
}
