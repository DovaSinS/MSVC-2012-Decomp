// Operand access for the global-register pass.
#include "tuple.h"

// @ 0x101c3a00 exact
Tuple *GrgGetOpeqSrc(Tuple *t, unsigned char index)
{
    Tuple *p = t->src;
    while (index-- > 1)
        p = p->next;
    return p;
}
