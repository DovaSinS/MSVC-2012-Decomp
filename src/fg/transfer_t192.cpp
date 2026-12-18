// Finding the tuple that a branch transfers control to.
#include "tuple.h"

// @ 0x100485d0 open schedule: the build combines the two decrements into add eax,-2 and merges the two null-return tails
Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *target)
{
    unsigned kind = t->kind - 0x11;
    if (kind == 0) {
        Tuple *src = t->src;
        if (src->kind == 4)
            return src->field_24 == target->field_2c ? t : nullptr;
        return nullptr;
    }
    kind--;
    kind--;
    if (kind == 0) {
        if (target == t->condSetterList)
            return t;
        Tuple *head = (Tuple *)t->field_40;
        for (Tuple *p = head->next; p; p = p->next) {
            if (target == p->prev)
                return p;
        }
        return nullptr;
    }
    return nullptr;
}
