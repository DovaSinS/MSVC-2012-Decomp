#include "fleet/p2dpc_s016.h"

struct tagSYM;
class PointsToAnalysis {
public:
    char pad[0x40];
    void *bv;
private:
    void TrackMultiDep(tagSYM *a, tagSYM *b);
    void WalkMBAssignSDSU(tagSYM *a, tagSYM *b);
};

// @ 0x10237990 open other: the loop walks an SDSU chain from field_18; the source of the chain is not yet known
void PointsToAnalysis::WalkMBAssignSDSU(tagSYM *a, tagSYM *b)
{
    tagSYM *p = *(tagSYM **)((char *)b + 0x18);
    if (!p) return;
    tagSYM *q = *(tagSYM **)((char *)p + 0x30);
    if (*(unsigned char *)((char *)q + 0xc) == 6)
        p = *(tagSYM **)((char *)q + 0x24);
    for (;;) {
        q = *(tagSYM **)((char *)p + 0xc);
        if (!q) break;
        tagSYM *n = *(tagSYM **)((char *)q + 0x30);
        if (*(unsigned char *)((char *)n + 0xc) == 6)
            n = *(tagSYM **)((char *)n + 0x24);
        TrackMultiDep(a, n);
        p = *(tagSYM **)((char *)p + 0x24);
        if (!p) break;
    }
}
