// Choosing a physical register to make available.
#include "fleet/ncolor_internal_s003.h"

struct tagSYM {
    unsigned bits;
    int field_4;
    int field_8;
    int field_c;
};

// Notes (measured with tools/check.py; the body is still the stub; a first whole body is in the description of the pull request that added these notes):
//  - fleet/ncolor_internal_s003.h declares `unsigned SbvCount(tagBV *)`; the public name is ?SbvCount@@YIKPAUtagBV@@@Z,
//    which returns unsigned long (K). It also declares `tagBV *tls_f654[64]` (an array); this function reads a pointer
//    to a table of tuples, so it needs `extern __declspec(thread) Tuple **tls_f654;` and cannot include that header.
//  - the function walks the tuples from tls_f654[start] to the one after tls_f654[end], twice per instruction tuple
//    (sources, then destinations: `!pass ? t->src : t->dst`), clearing in bv every register bit its register leaves use or
//    alias; it returns the register when the count reaches 0, otherwise the first set bit of bv (SbvNext), preferring a
//    bit absent from the preference set tls_f688[*out].
//  - what brought a whole body from 592 to 617 of 615 bytes (94% of the instructions): the leaf's register chosen by if / else-if / else
//    with an explicit `reg = 0; found = 1;` in the branch where the home symbol equals sym (and the
//    NColGetPhysregAssignedAtAppear call first), and `t = tls_f654[start]; *out = start;` before the loop.
//  - left: (a) the stop tuple is kept in eax at the back edge (cmp edx,eax) where the original compares cmp edx,[ebp-0x18],
//    with the stop and t slots swapped; (b) test eax,0xa0000 where the original has and eax,0xa0000; (c) home->field_c is
//    loaded once for the compare where the original compares [eax+0xc] against sym and loads it again later.
// @ 0x10222580 open other: not yet implemented; the original is a 615-byte two-pass search over overlapping regions
tagSYM *NColSelectPhysregToMakeAvail(tagSYM *a, unsigned b, unsigned c, tagBV *d, unsigned int *e)
{
    return a;
}
