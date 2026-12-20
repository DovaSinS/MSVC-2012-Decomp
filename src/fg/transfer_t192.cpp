// Finding the tuple that a branch transfers control to.
#include "tuple.h"

// @ 0x100485d0 forced 0,9,10,12,13,1,8,2,3,4,5,6,7,11
Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *target)
{
    switch (t->kind) {
    case 0x11: {
        // A branch to a label: a target that is no label compares as label number 0.
        Tuple *src = t->src;
        int label = src->kind == 4 ? src->field_24 : 0;
        return label == target->field_2c ? t : nullptr;
    }
    case 0x13: {
        if (target == t->condSetterList)
            return t;
        for (Tuple *p = (Tuple *)t->field_40; p; p = p->next) {
            if (target == p->prev)
                return p;
        }
        return nullptr;
    }
    }
    return nullptr;
}
