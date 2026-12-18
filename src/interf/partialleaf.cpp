// Testing whether a leaf tuple partially interferes with a symbol.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ebdc;             // flag at +0xebdc of the thread's block

int __fastcall ItfSymsPartialInterf(tagSYM *, tagSYM *);
int __fastcall ItfIsMemberOfPas(tagSYM *, unsigned);
int __fastcall ItfStackLocIsMemberOfPas(tagSYM *, unsigned);

// @ 0x101b1ed0 open layout: the original splits cases 2, 6 and 11 into a 99-byte cold piece after the return and makes kind 1 the fall-through with `dec eax / jne`; this build lays the switch cases out inline in the opposite order, with the tail-call epilogues shared differently. No /O or ltcg variant moved the blocks. Not provable here: c2scope not set up
int __fastcall ItfPartialInterfSymLeaf(tagSYM *sym, Tuple *t)
{
    switch (t->kind) {
    case 1:
        if (!t->reg || t->reg->byte_8 == 2)
            return ItfSymsPartialInterf(sym, t->sym);
        break;
    case 2:
        return ItfSymsPartialInterf(sym, t->sym);
    case 6:
        if (*(volatile unsigned *)&tls_ebdc)
            return ItfStackLocIsMemberOfPas(sym, (unsigned)t->sym);
        return ItfIsMemberOfPas(sym, (unsigned)t->sym);
    case 11:
        if (*(volatile unsigned *)&tls_ebdc)
            return ItfStackLocIsMemberOfPas(sym, (unsigned)t->reg);
        return ItfIsMemberOfPas(sym, (unsigned)t->reg);
    }
    return 0;
}
