// String hash table lookup and insertion.
#include "fleet/bgi_s029.h"

struct _tag_StringHashTable { unsigned buckets; void **table; };

// @ 0x101c8f30 open other: the original inlines a two-byte-at-a-time strcmp with cmp/test-bl branches and keeps name in edi without a stack frame; the build calls strcmp and needs an ebp frame holding the name pointer
void *__fastcall StringHashGet(struct _tag_StringHashTable *table, const char *name)
{
    unsigned h = ModHashName(name) % table->buckets;
    void *entry = table->table[h];
    while (entry) {
        const char *a = *(const char **)entry;
        const char *b = name;
        int diff;
        while ((diff = (unsigned char)*a - (unsigned char)*b) == 0 && *a) {
            a += 2; b += 2;
            diff = (unsigned char)a[-1] - (unsigned char)b[-1];
            if (diff != 0) break;
        }
        if (diff == 0)
            return entry;
        entry = *(void **)((char *)entry + 8);
    }
    return 0;
}

// @ 0x101c8f90 exact
void __fastcall StringHashPut(struct _tag_StringHashTable *table, const char *name, void *value)
{
    unsigned h = ModHashName(name) % table->buckets;
    void *e = getmem(4, 12);
    *(const char **)e = name;
    *(void **)((char *)e + 4) = value;
    *(void **)((char *)e + 8) = 0;
    void **tablebase = table->table;
    void **slot = tablebase + h;
    void *first = *slot;
    if (!first) {
        *slot = e;
        return;
    }
    void *cur = first;
    while (*(void **)((char *)cur + 8))
        cur = *(void **)((char *)cur + 8);
    *(void **)((char *)cur + 8) = e;
}
