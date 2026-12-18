// Taking the front item off the loop optimiser's candidate, scratch and delete lists.
#include "tuple.h"

struct tagGOPTLIST;
tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);

extern __declspec(thread) tagGOPTLIST *tls_ddc0;  // the candidates
extern __declspec(thread) tagGOPTLIST *tls_ddc4;  // the scratch tuples
extern __declspec(thread) tagGOPTLIST *tls_ddc8;  // the tuples to delete

// @ 0x1015f160 exact
Tuple *LoptGetDeleteList()
{
    Tuple *t;
    tls_ddc8 = GoptListPop(tls_ddc8, (void **)&t);
    return t;
}

// @ 0x1015f190 exact
Tuple *LoptGetScratch()
{
    Tuple *t;
    tls_ddc4 = GoptListPop(tls_ddc4, (void **)&t);
    return t;
}

// @ 0x1015f3f0 exact
Tuple *LoptGetCandidate()
{
    Tuple *t;
    tls_ddc0 = GoptListPop(tls_ddc0, (void **)&t);
    return t;
}
