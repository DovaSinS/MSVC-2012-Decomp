// build: /O2
#include "mod.h"

struct tagL2SYMTAB {
    tagSYMBOL *buckets[0x4000];
};
extern tagL2SYMTAB L2Symtab;
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);

// @ 0x1011db50 forced 0,3,1,2,4,5; speed off
tagSYMBOL *ModL2SymLook(unsigned long key)
{
    unsigned bucket = (key ^ (key >> 16)) & 0x3fff;
    for (tagSYMBOL *sym = L2Symtab.buckets[bucket]; sym; sym = sym->nextL2)
        if (sym->key == key)
            return sym;
    return 0;
}

// @ 0x10117b80 forced 0,1,2,3,6,4,5; speed off
void ModDoTransitiveReferenceClosure(tagSYMBOL *sym, int mode)
{
    if (sym->kind == 4) {
        if ((sym->typeInfo & 0x8000) && (sym->flags5c & 0x20))
            ModMarkExtEntryReferenced(sym, mode);
        else if ((sym->typeInfo & 0x10000) && (sym->flags36 & 1))
            ModMarkWeakEntryReferenced(sym, 1);
    }
}
