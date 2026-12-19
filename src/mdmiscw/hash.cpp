// The token hash table in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

struct HashEntry {
    HashEntry *next;
    tagSYMBOL *sym;
    unsigned long token;
};

struct HashTable {
    char field_0[0x33c];
    HashEntry **buckets;                             // +0x33c
};

// The hash table pointer is the thread-local at offset 0x850.
struct MdTls {
    char field_0[0x850];
    HashTable *volatile hash;
};
extern __declspec(thread) MdTls tls_0;
#define tls_850 (tls_0.hash)

// @ 0x101f7810 exact
tagSYMBOL *WvmHashLookupToken(unsigned long token)
{
    HashEntry **buckets = tls_850->buckets;
    if (!buckets)
        return 0;
    HashEntry *e = buckets[token & 0x3ff];
    while (e) {
        if (e->token == token)
            return e->sym;
        e = e->next;
    }
    return 0;
}

// @ 0x101f7850 exact
void WvmHashStoreToken(unsigned long token, tagSYMBOL *sym)
{
    // The volatile hash pointer is reloaded after each getmem call, as in
    // the original; getmem takes (pool, size).
    if (!tls_850->buckets)
        tls_850->buckets = (HashEntry **)getmem(4, 0x1000);
    unsigned idx = token & 0x3ff;
    HashEntry *e = (HashEntry *)getmem(4, 0xc);
    e->next = tls_850->buckets[idx];
    tls_850->buckets[idx] = e;
    e->token = token;
    e->sym = sym;
}
