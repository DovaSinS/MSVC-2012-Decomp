// Moving large-memory intrinsics.
#include "fleet/bgi_s029.h"

// @ 0x101c89c0 exact
Tuple *__fastcall MoveLgMbargIntrinsic(Tuple *t, Tuple *where)
{
    Tuple::Unlink(t);
    Tuple::InsertBefore(where, t);
    Tuple *src = t->src;
    while (src) {
        if (((1 << src->kind) & 6) != 0) {
            Tuple *def = (Tuple *)*(unsigned *)((char *)src + 0x24);
            if (*(unsigned *)((char *)def + 0x18)) {
                Tuple *sub = (Tuple *)*(unsigned *)((char *)def + 0x18);
                Tuple::Unlink(sub);
                Tuple::InsertBefore(t, sub);
                t = sub;
            }
        }
        src = (Tuple *)src->next;
    }
    return t;
}
