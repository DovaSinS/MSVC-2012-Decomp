// Total and partial interference tests between two symbols (interf.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ebdc;

// @ 0x100e4610 open regalloc: the original keeps the first symbol in esi and its block in ebx, and places the kind-filter block before the TLS test; this build keeps the block in esi and orders the tests differently
int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b)
{
    tagSYM *block = a->field_c;
    if (block == b->field_c) {
        if (a->field_28 <= b->field_28 &&
            a->field_24 + a->field_28 >= b->field_24 + b->field_28)
            return 1;
    }
    if (!tls_ebdc)
        return 0;
    unsigned char ka = a->byte_8, kb = b->byte_8;
    if (ka == 3 || ka == 5 || ka == 6) {
        if (kb != 3 && kb != 5 && kb != 6)
            return 0;
        if (ka == 4 && kb != 4)
            return 0;
        int offa = a->field_28 - block->field_28 + ((tagSYM *)block->field_4)->field_18;
        int offb = b->field_28 - b->field_c->field_28 + ((tagSYM *)b->field_c->field_4)->field_18;
        if (offa < offb)
            return 0;
        if (a->field_24 + offa > b->field_24 + offb)
            return 1;
        return 0;
    }
    return 0;
}

// @ 0x100e50f0 open regalloc: the same shape as the total test but the original shares the kind checks in a cold block; this build duplicates them and keeps the second symbol's block in ebx
int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b)
{
    if (a == b)
        return 1;
    tagSYM *block = a->field_c;
    if (block != b->field_c) {
        if (!tls_ebdc)
            return 0;
        unsigned char ka = a->byte_8, kb = b->byte_8;
        if (ka != 4 && ka != 3 && ka != 5 && ka != 6)
            return 0;
        if (kb != 3 && kb != 5 && kb != 6)
            return 0;
        int offa = a->field_28 - block->field_28 + ((tagSYM *)block->field_4)->field_18;
        int offb = b->field_28 - b->field_c->field_28 + ((tagSYM *)b->field_c->field_4)->field_18;
        if (offa >= b->field_24 + offb)
            return 0;
        if (offb < a->field_24 + offa)
            return 1;
        return 0;
    }
    if (b->field_24 + b->field_28 <= a->field_28)
        return 0;
    if (b->field_28 < a->field_24 + a->field_28)
        return 1;
    return 0;
}
