// Counting the high (leading) zero bits of a tuple's small integer value.
#include "fleet/tuple_s012.h"

// @ 0x10142920 open regalloc: compiler gives lo=ebx, hi=edi, count=edx; original lo=edx, hi=ebx, count=esi
int __fastcall SzoHiZeros(Tuple *t)
{
    unsigned lo = t->field_28;
    unsigned hi = t->field_2c;
    unsigned count = 0;
    switch ((unsigned short)t->type.bits & 0xfff) {
    case 1: {
        unsigned v = (unsigned char)lo;
        if (!v) return 8;
        while (!(v & 0x80)) { ++count; v += v; }
        return count;
    }
    case 2: {
        unsigned v = (unsigned short)lo;
        if (!v) return 16;
        while (!(v & 0x8000)) { ++count; v += v; }
        return count;
    }
    case 4:
        if (!lo) return 32;
        while (!(lo & 0x80000000u)) { ++count; lo += lo; }
        return count;
    case 8:
        if (!(lo | hi)) return 64;
        while (!(hi & 0x80000000u)) {
            hi = (hi << 1) | (lo >> 31);
            ++count;
            lo += lo;
        }
        return count;
    }
    return count;
}
