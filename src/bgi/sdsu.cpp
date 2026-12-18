// SDSU source checks.
#include "fleet/bgi_s029.h"

// @ 0x101c6d80 open frame: the original sets up a full ebp frame with [ebp-4] for the end argument and keeps the source list in ebx/esi; the build uses a leaner prologue with edi holding the end and cannot reproduce the register shuffle
int __fastcall HasBrokenSDSUSrc(Tuple *t, Tuple *end)
{
    Tuple *src = t->src;
    if (!src)
        return 0;
    unsigned char kind = src->kind;
    if (!(((1 << kind) & 6) != 0))
        return 0;
    Tuple *a = (Tuple *)src->type.bits;
    if (!*(unsigned *)((char *)a + 0x18))
        return 0;
    if (IsBetween((Tuple *)src->type.bits, t, end))
        src = (Tuple *)src->next;
    else
        return 1;
    while (src) {
        if (((1 << src->kind) & 6) != 0)
            return 1;
        src = (Tuple *)src->next;
    }
    return 0;
}
