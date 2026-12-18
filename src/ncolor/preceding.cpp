// Whether a symbol has a def earlier in the same block as an instruction.
#include "fleet/tuple_s003.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *sym;                                       // 0xc
};

Tuple *FindDstSym(Tuple *, tagSYM *);

// @ 0x101a5640 open layout: the original tests the tuple kind at the top of the backward walk; c2 rotates the loop and puts that test at the bottom
int NColSymHasPrecedingDefInSameBlock(tagSYM *sym, Tuple *instr)
{
    tagSYM *real = sym->sym;
    Tuple *t = instr->prev;
    while (t->kind != KIND_BLOCK) {
        if (!(t->flags & TUPLE_IS_INSTR))
            return 0;
        if (FindDstSym(t, real))
            return 1;
        t = t->prev;
    }
    return 1;
}
