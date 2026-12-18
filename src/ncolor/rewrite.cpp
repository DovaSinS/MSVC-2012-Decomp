// Rewriting the tuple on a candidate's list that stands for a register.
// build: ltcg
#include "fleet/ncolor_s003.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *sym;
};

Tuple *NColFindAppearOnList(Tuple *t, tagSYM *sym)
{
    while (t) {
        if (t->kind == KIND_REG && t->field_28 == 0 && ((tagSYM *)t->field_24)->sym == sym)
            break;
        t = t->next;
    }
    return t;
}

tagSYM *NColMdGetSubreg(Tuple *, tagSYM *, tagSYM *);

// @ 0x100c67c0 exact
void NColRewriteAppearOnList(Tuple *unused, Tuple *list, tagSYM *reg, tagSYM *subreg)
{
    Tuple *found = NColFindAppearOnList(list, reg);
    if (found)
        found->field_28 = (int)NColMdGetSubreg(found, reg, subreg);
}
