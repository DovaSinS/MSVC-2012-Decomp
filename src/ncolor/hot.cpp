// Assigning hot blocks to clusters.
#include "fleet/ncolor_internal_s003.h"

struct HotBlock {
    unsigned first;                                 // 0x0
    unsigned second;                                // 0x4
    char pad[0x10];                                 // total 0x18
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) HotBlock *tls_f680;
extern __declspec(thread) unsigned *tls_f684;

// @ 0x10220f60 exact
int NColAddingHotTraceToCluster(tagBLOCK *block, unsigned cluster)
{
    tagNCOLTRACE *t = tls_f648[block->cluster].trace;
    if (!t)
        return 0;
    tagBV *bv = (tagBV *)t->blocks;
    tagSBVNEXTPOS pos;
    unsigned b = SbvNextEx(bv, &pos);
    while (b != (unsigned)-1) {
        if (tls_f684[b])
            return 0;
        if (tls_f680[b].first == cluster && tls_f680[b].second == cluster)
            return 0;
        b = SbvNextEx(0, &pos);
    }
    return 1;
}
