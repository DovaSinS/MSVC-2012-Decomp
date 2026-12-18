// build: ltcg
// The debug checker's temporary expression list, indexed by the source symbol.
#include "fleet/tuple_s082.h"

struct SymInfo {
    unsigned char pad[0x20];
    unsigned short field_20;
};
struct tagSYM {
    unsigned char pad_c[0xc];
    SymInfo *field_c;
    unsigned char pad_18[0x18 - 0x10];
    void *field_18;
};
struct symlist {
    symlist *next;
    tagSYM *sym;
};
struct symtable {
    int count;
    symlist *buckets[256];
};

// The thread's free list of temporaries lives at offset 0xdb0c in its block.
struct DbTmpState {
    unsigned char pad[0xdafc];
    symlist *free;
};
extern __declspec(thread) DbTmpState tls_0;

template <class T> T *__fastcall MscListNew(int size, T **freeList);

// @ 0x101bdd10 open
// other: 249-byte SDSU range checker with nested tmp-list walks; not attempted.
int __fastcall DbCheckSdsuRange(Tuple *a, Tuple *b) { return 0; }

// @ 0x101bde10 exact
extern "C" unsigned long __tls_index;

symlist *__fastcall DbTmpNew()
{
    return MscListNew<symlist>(__tls_index, &tls_0.free);
}

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101bdce0 exact
template <class T> __declspec(noinline) T *__fastcall MscListNew(int size, T **freeList)
{
    T *result;
    if (freeList && *freeList) {
        result = *freeList;
        *freeList = result->next;
        result->next = 0;
        result->sym = 0;
    } else {
        result = (T *)getmem(0x15, sizeof(T));
    }
    return result;
}

// @ 0x101bde30 exact
int __fastcall addtmp(symtable *table, tagSYM *sym)
{
    unsigned short index = sym->field_c->field_20 & 0x3fc;
    symlist *tmp = DbTmpNew();
    tmp->sym = sym;
    tmp->next = table->buckets[index];
    table->buckets[index] = tmp;
    ++table->count;
    return 1;
}

// @ 0x101bde70 open
// regalloc: the original keeps sym in edx and its SymInfo in ebx; cl 17 picks other registers.
int __fastcall removetmp(symtable *table, tagSYM *sym)
{
    if (!table->count)
        return 0;
    unsigned index = sym->field_c->field_20 & 0x3fc;
    symlist *p = table->buckets[index];
    if (!p)
        return 0;
    if (p->sym->field_c == sym->field_c && p->sym->field_18 == sym->field_18) {
        table->buckets[index] = p->next;
        p->next = tls_0.free;
        tls_0.free = p;
        --table->count;
        return 1;
    }
    for (;;) {
        symlist *n = p->next;
        if (n->sym->field_c == sym->field_c && n->sym->field_18 == sym->field_18) {
            p->next = n->next;
            n->next = tls_0.free;
            tls_0.free = n;
            --table->count;
            return 1;
        }
        p = n;
        if (!p->next)
            return 0;
    }
}
