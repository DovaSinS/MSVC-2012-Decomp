// Merging and inheriting traces.
#include "fleet/ncolor_internal_s003.h"

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;

// @ 0x102223e0 open frame: the original reserves 0xc bytes of spills with sub esp,0xc; the build reserves two dwords with push ecx/push ecx
void NColMergeTraces(int a, int b)
{
    int sa = a, sb = b;
    tagNCOLBLOCKDATA *blocks = tls_f648;
    tagNCOLBLOCKDATA *ba = blocks + a;
    tagNCOLBLOCKDATA *bb = blocks + b;
    tagNCOLTRACE *t = ba->trace;
    if (!t) {
        t = bb->trace;
        if (!t)
            t = NColNewTrace();
    }
    if (ba->trace != t)
        NColSetBlockTrace(t, sa);
    if (bb->trace != t)
        NColSetBlockTrace(t, sb);
}

// @ 0x10222230 open frame: the original reserves 0xc bytes of spills with sub esp,0xc; the build reserves two dwords with push ecx/push ecx
void NColInheritTrace(int from, int to)
{
    tagNCOLBLOCKDATA *blocks = tls_f648;
    tagNCOLBLOCKDATA *bf = blocks + from;
    tagNCOLBLOCKDATA *bt = blocks + to;
    tagNCOLTRACE *f = bf->trace;
    tagNCOLTRACE *t;
    if (!f) {
        f = NColNewTrace();
        NColSetBlockTrace(f, from);
    }
    t = bt->trace;
    if (!t) {
        t = NColNewTrace();
        NColSetBlockTrace(t, to);
    }
    SbvOr((tagBV *)f->blocks, (tagBV *)t->blocks);
}
