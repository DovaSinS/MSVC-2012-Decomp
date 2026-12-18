// Traces: sets of blocks that share a register allocation.
#include "fleet/ncolor_internal_s003.h"
#include "pool.h"

extern __declspec(thread) tagNCOLTRACE * volatile tls_f6b4;   // free trace list

// @ 0x102221d0 exact
void NColFreeTrace(tagNCOLTRACE *trace)
{
    if (trace->blocks)
        SbvFree(trace->blocks);
    trace->next = tls_f6b4;
    tls_f6b4 = trace;
}

// @ 0x10222450 exact
tagNCOLTRACE *NColNewTrace()
{
    tagNCOLTRACE *trace;
    if (!tls_f6b4) {
        trace = (tagNCOLTRACE *)getmem(8, 4);
    } else {
        trace = tls_f6b4;
        tls_f6b4 = trace->next;
    }
    tagBV *bv = BvAllocPbv(MP_8);
    bv->width = 8;
    trace->blocks = bv;
    return trace;
}

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;

// @ 0x102227f0 exact
void NColSetBlockTrace(tagNCOLTRACE *trace, int block)
{
    tagNCOLBLOCKDATA *bd = tls_f648 + block;
    tagNCOLTRACE *old = bd->trace;
    tagNCOLTRACE *saved = old;
    tagSBVNEXTPOS pos;
    if (!old) {
        SbvSetBit((tagBV *)trace->blocks, block);
        bd->trace = trace;
        return;
    }
    unsigned b = SbvNextEx((tagBV *)old->blocks, &pos);
    while (b != (unsigned)-1) {
        SbvSetBit((tagBV *)trace->blocks, b);
        tagNCOLBLOCKDATA *target = tls_f648 + b;
        target->trace = trace;
        b = SbvNextEx(0, &pos);
    }
    NColFreeTrace(saved);
}
