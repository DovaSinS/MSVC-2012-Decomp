// build: ltcg
// Removing a label tuple when nothing uses it.
#include "tuple.h"

unsigned char __fastcall FgCanRemoveLabel(Tuple *t);

// @ 0x10048d00 open regalloc: the original keeps the input in esi and the inner pointer in ecx across calls; the build swaps them
unsigned char __fastcall FgRemoveLabelIfUnused(Tuple *t)
{
    Tuple *a = t->src;
    if (a) {
        Tuple *c = (Tuple *)a->type.bits;
        if (c && !a->next && c == t->prev) {
            if (c->opcode == 0x547) {
                Tuple::Unlink(c);
                Tuple::Free(c);
            }
        }
    }
    if (FgCanRemoveLabel(t)) {
        Tuple::RemoveLabel(t);
        return 1;
    }
    return 0;
}
