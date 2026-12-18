// LurDetermineWhileUnrollAmount: pick the unroll factor for a while loop.

#include "lur.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;

extern "C" int __fastcall allrem(__int64 a, __int64 b);
int __fastcall LurCountTuples(tagLOOP *loop, int *out, ...);

// layout: the tuple counts and the divisor search are complete, but the build shares the cold profile-driven
// branches into one path, allocates one dword less of frame, and keeps the counts in different locals/registers.
// @ 0x101a5120 open layout: the build shares the profile-driven cold branches and reserves one dword less
int __fastcall LurDetermineWhileUnrollAmount(tagLOOP *loop, __int64 limit, int *out1, int *out2, int *out3)
{
    int c0 = 0, c1 = 0, c2 = 0, c3 = 0, c4 = 0, c5 = 0, c6 = 0, c7 = 0, c8 = 0, c9 = 0, c10 = 0;
    if (!LurCountTuples(loop, &c0, &c1, &c2, &c3, &c4, &c5, &c6, &c7, &c8, &c9, &c10))
        return 0;
    *out1 = c1;
    *out2 = c2;
    *out3 = c10;
    if (c0 <= 0x60) {
        int factor = 2;
        if (tls_1073c == factor) {
            __int64 lo = limit;
            int hi = (int)(limit >> 32);
            if (hi >= 0) {
                if (lo > 0x40 && hi > 0 && lo <= 0x3e8) {
                    for (int d = 6; d > factor; --d) {
                        if (!allrem(lo, d)) { factor = d; break; }
                    }
                }
            } else {
                factor = 4;
            }
            return (tls_1073c > 0 ? 0 : -2) + factor;
        }
        if (c2 > 0)
            return c6 ? 8 : 4;
        if (c0 < 0xc)
            return 4;
    }
    return 4;
}
