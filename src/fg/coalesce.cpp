// Coalescing non-volatile memory references.
#include "fleet/tuple_s012.h"

// @ 0x101c1f00 open regalloc: the build needs an extra mov ecx to pass the list tail to GetListTail
void __fastcall FgCoalesceNBRefs(Tuple *a, Tuple *b)
{
    Tuple::Unlink(a);
    a->next = b->dst;
    b->dst = a;
    Tuple *tail_src = a->dst;
    if (tail_src) {
        Tuple *tail = Tuple::GetListTail(tail_src);
        tail->next = tail_src;
        a->dst = nullptr;
    }
}
