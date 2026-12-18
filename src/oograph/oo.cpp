// The optimisation/object graph.
#include "../include/oo.h"

// Is `ancestor` reached from `node` by repeatedly following field_8?
// @ 0x101f21c0 exact
int ooIsAncestorNode(tagOONODE *ancestor, tagOONODE *node)
{
    tagOONODE *p = node->field_8;
    while (p) {
        p = p->field_8;
        if (p == ancestor)
            return 1;
        p = p->field_8;
    }
    return 0;
}

// Is the token `ancestor` an ancestor of the token `node` in the hash?
// @ 0x101f21e0 exact
int ooIsAncestorToken(tagOOHASH *hash, unsigned ancestor, unsigned node)
{
    return ooIsAncestorNode(ooFindType(hash, ancestor), ooFindType(hash, node));
}
