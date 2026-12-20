// build: ltcg
// NumZeroBits (bgi.obj). The whole-program link knows that SSGetBESym leaves ecx (its argument) alone, so `a` is
// read from ecx after the call. The body below stands in for SSGetBESym (0x1005fc70, still open in
// p2symtab-accessors/attributes.cpp: a lookup in the thread's front-end symbol map); like the original it only
// uses eax and edx and leaves its argument in ecx.
#include "fleet/bgi_s028.h"

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
extern __declspec(thread) BeSymMap tls_858;

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymEntry *entry = tls_858.buckets[sym->field_28 & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// @ 0x101c8a60 exact
unsigned NumZeroBits(tagSYMBOL *a, tagSYMBOL *b)
{
    tagSYM *sym = SSGetBESym(a);
    unsigned c = (a->field_18 + 7 + sym->field_24) & ~7u;
    return (b->field_18 - c) >> 3;
}
