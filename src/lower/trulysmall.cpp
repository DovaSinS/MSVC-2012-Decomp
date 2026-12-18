// Lowering: whether a memory-barrier tuple is a truly small one.
#include "fleet/lower_main.h"

extern __declspec(thread) int tls_123f4;

// @ 0x10046470 open schedule: the original pushes esi at entry and keeps the rare base-type-7 check in a trailing block that jumps back to the shared body; every source form here starts the body only after both leading checks and pushes esi inside it
int __fastcall LoTrulySmallMB(Tuple *t)
{
    const unsigned limit = 8;
    unsigned base = t->type.BaseType();
    if (base != 6 && base != 7)
        return 0;
    unsigned short size = (unsigned short)t->type.bits;
    if ((size & 0xfff) == 0)
        return 0;
    if ((size & 0xfff) > limit)
        return 0;
    unsigned n = size & 0xfff;
    if ((n & (n - 1)) != 0)
        return 0;
    if (tls_123f4 != 0)
        return 0;
    if ((int)n <= 0)
        return 0;
    if (n == limit)
        return 1;
    return (int)n > 2 && n != 4;
}
