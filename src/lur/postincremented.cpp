#include "decls.h"

// @ 0x10089e70 open  layout: the profile keeps both test-at-top loops and all callee-saved pushes in the prologue; /O1 rotates the loops, sinks the pushes and allocates edi/esi differently
int __fastcall LurPostIncremented(Tuple *a, Tuple *b, Tuple *c, Tuple *d, tagLOOP *loop)
{
    Tuple *p = b->prev;
    while (p->kind == 0x19)             // KIND_BLOCK: walk back over block markers
        p = p->prev;
    if ((void *)p->reg != (void *)loop->latch)
        return 0;
    Tuple *wanted = a->dst;
    Tuple *q = b->next;
    while (q != c && q != d && q->kind != 0x19) {
        if (q->flags & 1) {
            Tuple *s = q->src;
            while (s && s->kind != 2)   // kind 2: a symbol reference operand
                s = s->next;
            if (s && s->sym->field_c == wanted->sym->field_c)
                return 0;
        }
        q = q->next;
    }
    return 1;
}
