// build: ltcg
// Removing a label tuple when nothing uses it.
#include "tuple.h"

unsigned char __fastcall FgCanRemoveLabel(Tuple *t);

// Defined here (the body of fg/coalesce.cpp) so the whole-program link knows Unlink leaves its argument in ecx:
// the original calls Free right after it with no reload.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x10048d00 open 96% layout: registers and size now the original's (Unlink's body above); the original puts the opcode-0x547 test with Unlink/Free in a cold block and the false return inline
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
