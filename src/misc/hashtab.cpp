// The compiler's small hash table, used for string interning in misc.obj.
#include "pool.h"

struct hashtab_entry {
    hashtab_entry *next;
    unsigned long key;
    unsigned long value;
};

struct hashtab {
    int pool;                                       // the pool every part is allocated from
    unsigned buckets;                               // 0x7f
    unsigned long (__fastcall *hash)(unsigned long);
    hashtab_entry **table;
};

extern unsigned long __fastcall RefTIHashTabFunc(unsigned long);

// @ 0x101d6fe0 exact
hashtab *__fastcall init_hashtab(int pool, int size, unsigned long (__fastcall *hash)(unsigned long))
{
    hashtab *t = (hashtab *)getmem(4, 16);
    t->pool = 4;
    t->buckets = 0x7f;
    t->hash = RefTIHashTabFunc;
    t->table = (hashtab_entry **)getmem(4, 0x1fc);
    return t;
}

// @ 0x101d7070 exact
void __fastcall put_hashtab(hashtab *t, unsigned long key, unsigned long value)
{
    hashtab_entry *e = (hashtab_entry *)getmem(t->pool, 12);
    unsigned i = t->hash(key) % t->buckets;
    e->next = t->table[i];
    e->key = key;
    e->value = value;
    t->table[i] = e;
}

// @ 0x101d6f90 exact
unsigned long __fastcall get_hashtab(hashtab *t, unsigned long key, int *found)
{
    unsigned i = t->hash(key) % t->buckets;
    for (hashtab_entry *e = t->table[i]; e; e = e->next) {
        if (e->key == key) {
            unsigned long value = e->value;
            *found = 1;
            return value;
        }
    }
    *found = 0;
    return 0;
}
