// Which values are available in which physical registers.
#include "fleet/ncolor_internal_s003.h"

// @ 0x10222a20 open regalloc: the original keeps reg in ebx, the block bit in esi and the TLS base in edi; the build keeps reg in edi, the bit in eax and the TLS base in esi
void NColTerminateAvailability(tagBV *bv, unsigned reg)
{
    char pos[12];
    unsigned b = SbvNextEx(bv, (tagSBVNEXTPOS *)pos);
    while (b != (unsigned)-1) {
        tagNCOLBLOCKDATA *block = tls_f650[b];
        if (!block->field_8)
            block->field_8 = reg;
        b = SbvNextEx(0, (tagSBVNEXTPOS *)pos);
    }
}
