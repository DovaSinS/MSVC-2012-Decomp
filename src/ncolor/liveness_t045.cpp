// Updating a lifetime's liveness at its uses.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct LivenessUse {
    LivenessUse *next;                              // 0x0
    int field_4;
    unsigned field_8;                               // 0x8
    unsigned field_c;                               // 0xc
};

struct tagNCOLLIFETIME {
    char pad[4];
    void *field_4;                                  // 0x4
    char pad2[8];
    LivenessUse *field_10;                          // 0x10
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f650[64];

void NColReplaceLivenessBits(tagNCOLBLOCKDATA *, tagNCOLBLOCKDATA *, unsigned, unsigned);
void NColMergeTupleRegions(LivenessUse **, LivenessUse *, int);

// @ 0x10187060 open regalloc: the original loads the block-table base into ebx once; the build reloads it in the loop
void NColUpdateLiveness(tagNCOLLIFETIME *dst, tagNCOLLIFETIME *src, int flag)
{
    unsigned dstBits = *(unsigned *)((char *)dst->field_4 + 0x38);
    unsigned srcBits = *(unsigned *)((char *)src->field_4 + 0x38);
    for (LivenessUse *u = src->field_10; u; u = u->next) {
        NColReplaceLivenessBits(tls_f650[u->field_8], tls_f650[u->field_c], srcBits, dstBits);
    }
    NColMergeTupleRegions(&dst->field_10, src->field_10, flag);
}
