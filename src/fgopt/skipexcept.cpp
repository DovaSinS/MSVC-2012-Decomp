// Skipping exception-handling blocks.
#include "fleet/tuple_s012.h"

// @ 0x101c2780 open other: the build merges the two similar search loops into one
Tuple *__fastcall FgSkipExceptBlock(Tuple *a)
{
    Tuple *t = a->next;
    while (t->kind == 0x14) {
        if (t->field_3c == a->field_3c)
            return t;
        t = t->next;
    }
    if (t->opcode != 0x573)
        return t;
    Tuple *p = t->next;
    int id = a->field_3c;
    while (p->kind == 0x14) {
        if (p->field_3c == id)
            return (Tuple *)id;
        p = p->next;
    }
    return p;
}
