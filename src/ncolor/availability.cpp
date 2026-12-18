// Which values are available in which physical registers.
#include "fleet/ncolor_internal_s003.h"

struct NColAvailState {
    char pad[0xf650];
    tagNCOLBLOCKDATA **avail;
};
extern __declspec(thread) unsigned char tls_0[0xf658];

// @ 0x10222a20 exact
void NColTerminateAvailability(tagBV *bv, unsigned block)
{
    tagSBVNEXTPOS pos;
    unsigned long reg = SbvNextEx(bv, &pos);
    if (reg != (unsigned long)-1) {
        NColAvailState *ctx = (NColAvailState *)(tls_0 + 8);
        do {
            tagNCOLBLOCKDATA *p = ctx->avail[reg];
            if (p->field_8 == 0)
                p->field_8 = block;
            reg = SbvNextEx(0, &pos);
        } while (reg != (unsigned long)-1);
    }
}
