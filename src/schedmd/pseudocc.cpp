// Whether a tuple is a pseudo condition-code definition that can be folded into its consumer.
#include "tuple.h"

extern int tls_index;
extern __declspec(thread) int tls_113f4;

// @ 0x100e51c0 open other: the original compares the two condition-code fields against tls_113f4+0x89e4 before touching the second argument, and walks both operand chains of the next tuple with the cursor in esi and the cc value in ebx; this source shares the walk in a helper and keeps the tuple in ecx, so the branches and registers of the search differ.
int __fastcall SchmdPseudoCCDef(Tuple *t, Tuple *next, Tuple *other)
{
    int cc = tls_113f4 + 0x89e4;
    if (t->field_24 != cc || t->field_28 != cc)
        return 0;
    Tuple *p = next->next;
    if (!p || p == other->next || !(p->flags & 1) || p->kind == 0x11)
        return 0;
    for (Tuple *e = p->src; e; e = e->next) {
        if (e->kind == 1 && e->field_28 == cc)
            return 0;
    }
    for (Tuple *e = p->dst; e; e = e->next) {
        if (e->kind == 1 && e->field_28 == cc)
            return 0;
    }
    return 1;
}
