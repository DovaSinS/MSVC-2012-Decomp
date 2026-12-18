// Small list helpers of the global optimiser.
#include "tuple.h"

struct tagGOPTLIST;
struct tagSYM {
    char pad_0[0x60];
    tagGOPTLIST *uses;                            // the uses still to visit
};

tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);

// @ 0x1015e140 exact
Tuple *GoptGetUse(tagSYM *sym)
{
    Tuple *use;
    sym->uses = GoptListPop(sym->uses, (void **)&use);
    return use;
}

// @ 0x101122e0 forced 0,1,4,5,2,3
int GoptSideEffectsInRange(Tuple *from, Tuple *to)
{
    Tuple *end = to->prev->next;
    Tuple *t = from;
    do {
        t = t->next;
        if (t == end)
            return 0;
    } while (!(t->flags & TUPLE_IS_INSTR));
    return 1;
}
