// Walking the global optimiser's lists.
#include "tuple.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};
struct AliasRef {
    char pad_0[0x25];
    unsigned char kind;
};
struct tagSYM {
    char pad_0[0x5c];
    tagGOPTLIST *aliasRefs;
};

// @ 0x1019fbc0 open regalloc: the original copies list to edx and keeps l in eax, next in ecx (loading next before item); forcing reg:*=eax plus a block order comes within a few bytes, not exact
Tuple *GoptWalkList(tagGOPTLIST **list)
{
    tagGOPTLIST *l = *list;
    if (!l)
        return 0;
    tagGOPTLIST *next = l->next;
    Tuple *item = (Tuple *)l->item;
    *list = next;
    return item;
}

// @ 0x10197e90 exact
void GoptSingleUseCpropAliasRefSym(tagSYM *sym)
{
    for (tagGOPTLIST *l = sym->aliasRefs; l; l = l->next)
        ((AliasRef *)l->item)->kind = 0xb;
}
