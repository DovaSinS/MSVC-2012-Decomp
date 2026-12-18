#include "tuple.h"
class RefCountingOpt {
    bool IsTrackableLifetime(Tuple *t);
    bool IsTrackableLifetimeInSsa(Tuple *t);
};

// A lifetime can be followed in SSA form only when the use has a definition link.
// @ 0x1004b9b0 forced 0,2,3,1
bool RefCountingOpt::IsTrackableLifetimeInSsa(Tuple *t)
{
    if (!t->ud_link)
        return false;
    return IsTrackableLifetime(t);
}
