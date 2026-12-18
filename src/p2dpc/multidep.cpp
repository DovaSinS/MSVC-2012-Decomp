#include "fleet/p2dpc_s016.h"

extern "C" unsigned char SbvTestBit(void *bv, unsigned bit);   // 0x100d3900
extern "C" void SbvSetBit(void *bv, unsigned bit);             // 0x10055950

class PointsToAnalysis {
public:
    char pad[0x40];
    void *bv;                                          // 0x40
private:
    int TrackMultiDep(tagSYM *a, tagSYM *b);
};

// @ 0x10237230 open regalloc: the original saves `this` on the stack (push ecx) and reloads it after the calls
int PointsToAnalysis::TrackMultiDep(tagSYM *a, tagSYM *b)
{
    int changed = 0;
    if (!SbvTestBit(bv, (unsigned)b->bv)) {
        SbvSetBit(bv, (unsigned)b->bv);
        changed = 1;
    }
    void *p = b->field_54;                             // 0x58
    if (*(char *)((char *)p + 0x4d) == 0) {
        changed = 0;
        *(char *)((char *)p + 0x4d) = 1;
        changed = 1;
    }
    void *q = a->field_54;                             // 0x58
    if (*(char *)((char *)q + 0x4e) == 0) {
        changed = 0;
        *(char *)((char *)q + 0x4e) = 1;
        changed = 1;
    }
    return changed;
}
