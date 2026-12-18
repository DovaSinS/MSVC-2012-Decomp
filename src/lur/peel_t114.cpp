// Peeling one iteration of a loop, lur.obj.
#include "lur.h"

Tuple *LurDeriveBottomOfCopy(Tuple *copy);

// @ 0x10172c20 open frame: esi is saved at the start of the main block here, in the original's prologue; the rare block is also placed inline instead of in the cold area
Tuple *__fastcall LurPeelBody(tagLOOP *loop, Tuple *t, Tuple **out, Tuple *a, int b)
{
    (void)a; (void)b;
    Tuple *first = loop->header->field_1c->next;
    if (first != t) {
        Tuple::Unlink(first);
        Tuple *saved = t->next;
        t->next = 0;
        Tuple *copy = Tuple::CopyUniqueList(loop->header->field_1c, 0);
        t->next = saved;
        Tuple::InsertAfter(loop->header->field_1c, first);
        *out = LurDeriveBottomOfCopy(copy);
        return copy;
    }
    first->next = 0;
    *out = first;
    return first;
}
