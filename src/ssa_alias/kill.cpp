// Killing the values reaching a call.
#include "ssa.h"

// @ 0x10188670 open layout: the cold register-set path is placed after the function in the original
void SsaOptKillWithCall(Tuple *t, tagBLOCK *block, SSACLASS cls)
{
    if (cls == SSACLASS_2)
        return;
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(tls_11478, &pos);
    while (idx != (unsigned)-1) {
        SsaKillObject *obj = (SsaKillObject *)tls_11460[idx];
        if (obj && obj->state == 3) {
            tagKillAct *child = obj->child;
            if (child)
                SsaOptKillWith(child);
        }
        unsigned lo = 0, hi = 0;
        if (block) {
            void *pos2 = *(void **)((char *)block + 0xc);
            if (pos2) {
                lo = *(unsigned *)((char *)pos2 + 4);
                hi = *(unsigned *)((char *)pos2 + 8);
            }
        }
        if (!(lo | hi)) {
            obj->state = 3;
        } else {
            unsigned bit = 0;
            if (lo) {
                unsigned long v = lo;
                bit = 0;
                while (!(v & 1)) { v >>= 1; ++bit; }
            } else {
                unsigned long v = hi;
                bit = 32;
                while (!(v & 1)) { v >>= 1; ++bit; }
            }
            unsigned long slot = bit + (unsigned long)t;
            lo &= BIT_clear_masks[slot & 0x3f];
            hi &= g_100011b4[slot & 0x3f];
            if (block) {
                Tuple *p = *(Tuple **)((char *)block + 0xc);
                while (p && p->kind == 0xa) {
                    SsaOptKillWithRegSet(p, t, block);
                    p = *(Tuple **)((char *)p + 4);
                }
            }
        }
        idx = SbvNextEx(0, &pos);
    }
}
