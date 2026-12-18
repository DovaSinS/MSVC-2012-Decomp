// ovcheck.obj: check whether a 64-bit subtraction overflowed.

class TupleType {
public:
    unsigned bits;
};

struct Mask {
    unsigned lo;
    unsigned hi;
};

extern const Mask g_100018d8[];
extern const Mask g_100018dc[];
extern const Mask g_10001920[];
extern const Mask g_10001924[];

// @ 0x101e0540 open regalloc: the original keeps the subtraction in edx:eax with separate jb/ja compares and spills masks to ebp+0x18/ebp-4; the build uses edi:ebx and merges the compares into jae. Otherwise the same operations.
int __fastcall OvSubtractOverflowed(__int64 a, __int64 b, TupleType type)
{
    unsigned sel = type.bits & 0x1f000;
    unsigned idx = type.bits & 0xfff;
    unsigned long long a64 = (unsigned long long)a;
    unsigned long long b64 = (unsigned long long)b;
    if (sel == 0x2000) {
        unsigned long long d = a64 - b64;
        unsigned lo_mask = g_10001920[idx].lo;
        unsigned hi_mask = g_10001924[idx].lo;
        unsigned dhi = (unsigned)(d >> 32) & hi_mask;
        unsigned dlo = (unsigned)d & lo_mask;
        unsigned ehi = hi_mask & (unsigned)(a64 >> 32);
        unsigned elo = lo_mask & (unsigned)a64;
        if (dhi < ehi)
            return 0;
        if (dhi > ehi)
            return 1;
        return dlo > elo;
    }
    unsigned mhi = g_100018d8[idx].lo;
    unsigned mlo = g_100018dc[idx].lo;
    unsigned a_hi = (unsigned)(a64 >> 32);
    unsigned a_lo = (unsigned)a64;
    unsigned b_hi = (unsigned)(b64 >> 32);
    unsigned b_lo = (unsigned)b64;
    unsigned x1 = mhi & a_lo;
    unsigned x2 = mlo & a_hi;
    unsigned y1 = mhi & b_lo;
    unsigned y2 = mlo & b_hi;
    if (x1 != y1)
        return 0;
    if (x2 == y2)
        return 1;
    unsigned long long d = a64 - b64;
    unsigned dlo = (unsigned)d & mhi;
    unsigned dhi = (unsigned)(d >> 32) & mlo;
    if (x1 != dlo || x2 != dhi)
        return 1;
    return 0;
}
