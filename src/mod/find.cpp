// build: /Oi
// Looking symbols up by their source-level names.
#include <string.h>
#include "mod.h"

// Find the definition symbol for a global reference with the given name.
// @ 0x101d7340 exact
tagSYMBOL *ModFindL2GlobDefSymByName(char *name)
{
    unsigned long hash = ModHashName(name);
    unsigned bucket = (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
    for (tagHASHBUCKET *b = L2NameSymtab.buckets[bucket]; b; b = b->next) {
        if (b->hash != hash)
            continue;
        tagSYMBOL *sym = b->symbol;
        if (!sym->name)
            continue;
        if (strcmp(sym->name, name))
            continue;
        if (sym->kind == 1) {
            unsigned t = (sym->typeInfo >> 5) & 0xf;
            if (t == 1 || t == 3)
                return sym;
        } else if (sym->kind == 4) {
            if ((sym->typeInfo & 0x1e0) == 0xa0)
                return sym;
        }
    }
    return 0;
}
