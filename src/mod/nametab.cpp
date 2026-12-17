// The L2 name -> symbol table and its free list.
#include "mod.h"

extern __declspec(thread) tagHASHBUCKET *tls_44c;

static unsigned nameBucket(unsigned long hash)
{
    return (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
}

// Insert `sym` under `hash` unless the symbol must not be merged.
// @ 0x101d7260 open other: cl 17 emits an extra `xor ecx,ecx` to set the unused pool argument of MscListNew; the original leaves ecx alone. With ltcg the argument is dropped, but the TLS offset of tls_44c is then emitted as 0x40 instead of 0x44c.
void ModAddSsrInNameSymtab(tagSYMBOL *sym, unsigned long hash)
{
    if (ModDontMergeSymbol(sym))
        return;
    tagHASHBUCKET **freeList = &tls_44c;
    tagHASHBUCKET *b = MscListNew<tagHASHBUCKET>(0, freeList);
    unsigned bucket = nameBucket(hash);
    b->symbol = sym;
    b->hash = hash;
    b->next = L2NameSymtab.buckets[bucket];
    L2NameSymtab.buckets[bucket] = b;
}

// Remove `sym` from the table and return its bucket to the free list.
// @ 0x101d72e0 exact
void ModDeleteSsrInNameSymtab(tagSYMBOL *sym)
{
    unsigned hash = ModHashName(sym->name);
    unsigned bucket = nameBucket(hash);
    tagHASHBUCKET **link = &L2NameSymtab.buckets[bucket];
    tagHASHBUCKET *b = *link;
    for (;;) {
        if (!b)
            return;
        if (b->symbol == sym)
            break;
        link = &b->next;
        b = b->next;
    }
    *link = b->next;
    tagHASHBUCKET **freeList = &tls_44c;
    b->next = *freeList;
    *freeList = b;
}
