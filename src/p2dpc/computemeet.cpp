struct PointsToAnalysis {
    union AddrOf {
        struct { unsigned first; unsigned second; } pair;
        unsigned words[2];
    };
    unsigned count;
private:
    void __thiscall ComputeSymToAddrMeet(AddrOf *a, const AddrOf *b);
};

// @ 0x1022c8c0 open regalloc: original keeps this in ebx and reuses the argument slot as a loop counter; this build uses different registers.
void __thiscall PointsToAnalysis::ComputeSymToAddrMeet(AddrOf *a, const AddrOf *b)
{
    unsigned i = 0;
    if (count == 0)
        return;
    while (i < count) {
        unsigned x = a[i].pair.first;
        unsigned y = b[i].pair.first;
        if (x == y) {
            if (a[i].pair.second != b[i].pair.second) {
                if ((x | a[i].pair.second) == 0) {
                    a[i].pair.first = y;
                    a[i].pair.second = b[i].pair.second;
                } else {
                    a[i].pair.first = 0xffffffff;
                    a[i].pair.second = 0;
                }
            }
        } else if ((x | b[i].pair.second) != 0) {
            a[i].pair.first = 0xffffffff;
            a[i].pair.second = 0;
        }
        ++i;
    }
}
