// interf.obj: the simple PAS number of a symbol, following the maps kept for it.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec48;
struct PasWord { unsigned lo, hi; };
extern __declspec(thread) PasWord *tls_ec1c;
extern __declspec(thread) tagSYM **tls_ebf4;
extern __declspec(thread) void **tls_ebf0;

unsigned ItfIsAggregatePasIndex(unsigned pas);
unsigned FbvCount(void *bv);

// @ 0x10179f00 open other: register and cold-block choices around the aggregate and leaf tests
tagSYM *__fastcall ItfSimplePasIndex(unsigned index)
{
    if (index < tls_ec48)
        return 0;
    unsigned slot = (index - tls_ec48) * 2;
    unsigned pas = tls_ec1c[slot].lo;
    if (ItfIsAggregatePasIndex(pas))
        return 0;
    if (!tls_ebf4[pas])
        return 0;
    void *obj = tls_ebf0[pas];
    if (!obj || *(int *)obj != 0)
        return 0;
    tagSYM *leaf = *(tagSYM **)((char *)obj + 4);
    if (leaf->byte_8 != 0xc)
        return FbvCount(0) == 1 ? leaf : 0;
    return 0;
}
