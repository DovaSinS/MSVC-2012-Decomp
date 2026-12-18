// Symbol table operations for SSR (safe region) symbols.
#include "mod.h"

// Return the SSR symbol that matches `sym`, or `sym` itself when there is none.
// The public name in the symbol file uses the old mangling PAU1@@ for its second
// argument; cl 17 spells the same type PAU1@0@. Name it by address instead.
// @ 0x101d72c0 exact
tagSYMBOL *sub_101d72c0(tagSYMBOL *sym, tagSYMBOL *)
{
    unsigned hash = ModHashName(sym->name);
    tagSYMBOL *found = ModFindL2Ssr(sym, hash, 0);
    return found ? found : sym;
}

// @ 0x101d7240 exact
void ModAddPendingNativeSymsReplacedByManaged(tagSYMBOL *sym)
{
    tagSYMLIST *node = (tagSYMLIST *)getmem(4, 8);
    tagSYMLIST *head = g_103e81a0;
    node->symbol = sym;
    node->next = head;
    g_103e81a0 = node;
}

// @ 0x101d7210 exact
void ModAddNotReadyList(tagSYMBOL *sym)
{
    tagSYMLIST *node = MscListNew<tagSYMLIST>(0x11, &g_103e81ac);
    node->symbol = sym;
    node->next = g_103e81b0;
    g_103e81b0 = node;
}

// Unlink `sym` from the list of SSR symbols being replaced.
// @ 0x101d7830 exact
void ModRemoveFromSsrList(tagSYMBOL *sym)
{
    if (sym->module != g_103e81b4)
        return;
    tagSYMLIST *p;
    for (p = g_103e81a8; p; p = p->next) {
        if (p->symbol == sym)
            break;
    }
    if (p)
        p->symbol = 0;
}

// Replace the SSR symbol stored under `old`'s name by `replacement`.
// @ 0x101d7860 forced 0,2,1,3
void ModReplaceSsrInNameSymtab(tagSYMBOL *old, tagSYMBOL *replacement)
{
    unsigned long hash = ModHashName(replacement->name);
    unsigned bucket = (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
    tagHASHBUCKET *b = L2NameSymtab.buckets[bucket];
    while (true) {
        if (b->symbol == old)
            break;
        b = b->next;
    }
    b->symbol = replacement;
}
