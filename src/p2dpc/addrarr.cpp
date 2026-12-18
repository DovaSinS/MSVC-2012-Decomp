#include "fleet/p2dpc_s016.h"

class PointsToAnalysis {
public:
    union AddrOf {
        unsigned d[2];
        bool operator!=(const AddrOf &o) const;
    };
    struct AddrArray {
        char pad_0[4];
        unsigned count;                        // 0x4
        char pad_8[4];
    };
    AddrArray arr;                             // 0x0
private:
    int IsSymToAddrArrsDifferent(const AddrOf *a, const AddrOf *b);
};

bool PointsToAnalysis::AddrOf::operator!=(const AddrOf &o) const
{
    return d[0] != o.d[0] || d[1] != o.d[1];
}

// @ 0x10234ac0 open regalloc: the original keeps this in edi, a in edx, b in ecx, i in esi and factors a-b; the build assigns other registers
int PointsToAnalysis::IsSymToAddrArrsDifferent(const AddrOf *a, const AddrOf *b)
{
    if (!a)
        return 0;
    if (!b)
        return 1;
    unsigned i = 0;
    while (i < arr.count) {
        if (a[i] != b[i])
            return 1;
        i++;
    }
    return 0;
}
