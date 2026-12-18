#include "decls.h"

// @ 0x10172da0 open  frame: registers, compares and call match, but the original reserves 12 bytes of locals (sub esp,0xc) where this build reserves 8 (two push ecx), and it places the loop test above the shared advance block
int __fastcall LurCanRemoveEntireLoop(tagLOOP *loop)
{
    Tuple *t = loop->header->field_1c->next;
    Tuple *first = t;
    Tuple *p = (Tuple *)loop->latch->field_20;
    Tuple *last = p->prev;
    Tuple *beforeLast = last->prev;
    for (; t; t = t->next) {
        if (t == last)
            return 1;
        if (t == first || t == beforeLast)
            continue;
        if (LurLinearStrideOverhead(t, loop))
            continue;
        return 0;
    }
    return 1;
}
