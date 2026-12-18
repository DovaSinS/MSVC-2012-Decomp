#include "impl.h"

// Pick the amount by which a loop should be unrolled.  LurCountTuples supplies
// the raw statistics and the rest of the function applies the many heuristics
// (trip-count divisibility, register pressure, POGO counts and size caps).
// @ 0x10086ac0 open other: the heuristic tree is reconstructed but its many
// blocks (312 bytes of cold code), register allocation and allrem/allmul call
// sequence are not reproduced byte for byte.
int __fastcall LurDetermineDoUnrollAmount(tagLOOP *loop, __int64 low, __int64 mid, __int64 high,
                                          int *p1, int *p2, int *p3, int *p4)
{
    int v28 = 0, v2c = 0, v18 = 0, v30 = 0, v34 = 0;
    int v4 = 0, v24 = 0, v20 = 0, v10 = 0, vc = 0, v8 = 0;
    int v14 = 0;

    if (!LurCountTuples(loop, &v14, &v28, &v2c, &v18, &v30, &v34,
                        &v4, &v24, &v20, &v10, &vc, &v8))
        return 0;

    *p4 = v14;
    *p1 = v8;
    *p2 = v4;
    *p3 = 0;
    int amount = 0;

    int trip = (int)low;
    int tripHi = (int)(low >> 32);
    if (trip || tripHi) {
        int full = LurCompletelyUnroll(loop, mid, high);
        if (full)
            return full;
    }

    // Basic size / count gates.
    int limit = v4 ? 0x18 : 0x68 + 0x18;
    if (v14 <= limit)
        return amount;
    if (!v10 || !vc)
        return amount;
    if (!v4 && (!v20 || !v24))
        return amount;

    *p4 = v4;
    if (!v4)
        return amount;
    if (v8 >= 0x10)
        return amount;

    amount = 10;
    int div = 2;

    if (tripHi > 0) {
        if (trip == 1 && tripHi < 0x3e8) { amount = v4 ? 0 : 6; return amount; }
    } else if (tripHi == 0) {
        if (trip <= 1) {
            if (v4 > 0 && vc) {
                int prod = (int)allmul((int)(mid >> 32), (int)mid, (int)(high >> 32), (int)high);
                LurTls *st = &tls_0;
                if (prod < st->field_1073c) {
                    amount = div;
                    return amount;
                }
            }
        }
    }

    if (v4 && !v18) {
        int rem = (int)allrem(trip, (int)low, div, 0);
        if (!rem) {
            int candidate = div;
            if (candidate >= amount)
                return amount;
            amount = candidate - 1;
        }
    }

    if (tripHi < 0) {
        amount = 6;
        return amount;
    }
    if (tripHi > 0) {
        amount = 2;
        if (v4 && v10 && v20 && v24) {
            int rem = (int)allrem(trip, (int)low, 5, 0);
            if (!rem) { amount = 5; return amount; }
            rem = (int)allrem(trip, (int)low, 4, 0);
            if (!rem) { amount = 4; return amount; }
            rem = (int)allrem(trip, (int)low, 3, 0);
            if (!rem) { amount = 3; return amount; }
        }
    }

    if (v14 > 0x32)
        return amount;
    amount = 2;
    if (v4 && !v18) {
        int rem = (int)allrem((int)(mid >> 32), (int)mid, 6, 0);
        if (rem) { amount -= 1; }
    }
    return amount;
}
