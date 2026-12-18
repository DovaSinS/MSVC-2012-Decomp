#include "fleet/optdbg_s039.h"

namespace CPPCollectionClasses {

// @ 0x101db140 open
// schedule: compiler tail-merges the final Append call and uses different loop registers
template<class A>
void String<A>::Append(char const *s)
{
    char *buf = field_110;
    if (buf && buf[field_0 - 1] == 0) {
        --buf;
        field_4 = buf;
        field_110 = buf;
    }
    char const *p = s;
    while (*p) {
        Append(p);
        ++p;
    }
    Append(p);
}

void force() { String<PooledMemoryAllocator<8> > s; s.Append("x"); }

} // namespace CPPCollectionClasses
