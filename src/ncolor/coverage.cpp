// Testing whether the ranges of a loop give lousy coverage.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) char *tls_f648;
extern "C" int g_103f99a4;   // FWvmSafe

struct tagNCOLREGION;
struct Indexed { char pad[0xb8]; unsigned idx; };
struct LoopObj { char pad[0x14]; Indexed *first; Indexed *second; };

extern "C" {
    LoopObj *__fastcall sub_10190d10(int);                                                // NColFindDeepestRange
    int __fastcall sub_10190d90(unsigned, unsigned, int, tagNCOLREGION *);                 // NColRangesCover
    int __fastcall sub_10190e50(tagNCOLREGION *, int, unsigned, unsigned, unsigned *, unsigned *); // NColEstablishBounds
}

// @ 0x10190c70 exact
int __fastcall NColIsLousyCoverage(tagNCOLREGION *region, int n, unsigned *p1, unsigned *p2, unsigned a5, unsigned a6)
{
    if (!tls_dcf4 || g_103f99a4)
        return 0;
    LoopObj *loop = sub_10190d10(n);
    if (!loop)
        return 0;
    unsigned lo = *(unsigned *)((char *)tls_f648 + loop->first->idx * 0x34 + 0x24);
    unsigned hi = *(unsigned *)((char *)tls_f648 + loop->second->idx * 0x34 + 0x58) - 1;
    if (a5 > lo || a6 < hi)
        return 0;
    if (sub_10190d90(lo, hi, n, region))
        return 0;
    sub_10190e50(region, n, lo, hi, p1, p2);
    return 1;
}
