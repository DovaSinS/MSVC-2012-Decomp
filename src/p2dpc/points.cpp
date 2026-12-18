#include "fleet/p2dpc_s016.h"

extern "C" unsigned char SbvTestBit(void *bv, unsigned bit);   // 0x100d3900
extern "C" void SbvSetBit(void *bv, unsigned bit);             // 0x10055950

class PointsToAnalysis {
public:
    void *state;                                       // 0x18
private:
    void TrackSym(tagSYM *s);
    void PopulateSym(tagSYM *s);
};

// @ 0x10237290 open regalloc: the original saves `this` in a stack slot (push ecx), the build keeps it in ebx
void PointsToAnalysis::TrackSym(tagSYM *s)
{
    void *bv = state;
    if (!SbvTestBit(bv, (unsigned)s->bv))
        SbvSetBit(bv, (unsigned)s->bv);
    PopulateSym(s);
}
