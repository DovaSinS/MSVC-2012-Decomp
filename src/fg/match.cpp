// Matching two simple instructions for machine description.
#include "fleet/tuple_s012.h"

// @ 0x101c2000 open other: the build omits the dead push/pop ecx and places the first failure inline
bool __fastcall FgMdMatchSimpleInstrs(Tuple *a, Tuple *b)
{
    bool result = false;
    unsigned short ax = *(unsigned short *)&a->type.bits ^ *(unsigned short *)&b->type.bits;
    if (!(ax & 0xfff)) {
        if (Tuple::LeafListsAreEquivalent(a->dst, b->dst)) {
            if (Tuple::LeafListsAreEquivalent(a->src, b->src))
                result = true;
        }
    }
    return result;
}
