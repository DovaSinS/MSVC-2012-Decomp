// Hash table insertion.  The two entry points share the bucket/bit-vector machinery.
#include "tuple.h"

struct tagSYM {
    char pad[0x1c];
    tagSYM *owner;               // 0x1c
    char pad2[0x24 - 0x20];
    void *field_24;
    unsigned field_28;
    char pad3[0x40 - 0x2c];
    unsigned field_40;
    char pad4[0x4c - 0x44];
    void *field_4c;
};
struct tagHASHENTRY {
    char pad[0x10];
    tagSYM *sym;                 // 0x10
};
struct tagSBV {
    unsigned base;               // 0
    unsigned bits1;              // 4
    unsigned bits2;              // 8
    tagSBV *next;                // 0xc
};

extern __declspec(thread) unsigned char tls_0[0x129c0];
extern int BIT_masks[];
extern int g_100013b4[];
extern void *g_103e79d4;
extern char g_100168a0[];

void *__fastcall getmem(unsigned size, unsigned pool);
tagSYM *__fastcall SymMakeHashVar(const TupleType type);
tagSBV *__fastcall SbvAlloc();
Tuple *__fastcall UseLeaf(Tuple *t);
void __cdecl HshMakeSrcList(unsigned n, ...);
tagHASHENTRY *__fastcall HshFindEntry(unsigned slot, const TupleType type);
Tuple *__fastcall HshUseSrcList();

// @ 0x101842e0 open other: the original's stack frame and the order of its bucket walk cannot be reproduced by this source; several values are kept in the original's registers rather than stack slots
tagHASHENTRY * __fastcall sub_101842e0(unsigned slot, const TupleType type)
{
    tagHASHENTRY *entry = (tagHASHENTRY *)getmem(0x14, 0xd);
    tagSYM *sym = slot == 0x53d ? (tagSYM *)g_103e79d4 : SymMakeHashVar(type);
    unsigned base = sym->field_28 & 0xffffffc0;
    tagSBV **bucket = (tagSBV **)&tls_0[0xe2b0];
    tagSBV *node = *bucket;
    while (node && node->base < base)
        node = node->next;
    if (!node || node->base != base) {
        tagSBV *fresh = SbvAlloc();
        fresh->base = base;
        fresh->next = node;
        node = fresh;
        *bucket = fresh;
    }
    unsigned bit = base & 0x3f;
    node->bits1 |= BIT_masks[bit];
    node->bits2 |= g_100013b4[bit];
    entry->sym = sym;
    sym->owner = (tagSYM *)entry;
    entry->pad[4] = (char)slot;
    *(unsigned *)&entry->pad[8] = type.bits;
    tagSYM *first = *(tagSYM **)&tls_0[0xe2b4];
    unsigned mask = 1 << ((unsigned char)first->field_24 & 0xff);
    (void)mask;
    tagSYM *tail = first;
    while (tail) {
        if ((first->field_40 & 0x40) == 0)
            tail->field_40 |= 0x40;
        tail = (tagSYM *)tail->field_24;
    }
    if (*(Tuple **)&tls_0[0xe2b8]) {
        unsigned off = 0xe2b0;
        Tuple *leaf = *(Tuple **)(&tls_0[off + 8]);
        while (leaf) {
            leaf->field_40 |= 0x40;
            off += 4;
            leaf = *(Tuple **)(&tls_0[off + 8]);
        }
    }
    unsigned index = *(unsigned *)&tls_0[0xe284];
    *(tagHASHENTRY **)&tls_0[0xe0f0 + index * 4] = entry;
    ++*(unsigned *)&tls_0[0xe284];
    if (slot == 0x4fe) {
        void *x = *(void **)&tls_0[0xe28c];
        *(void **)((char *)entry + 0x34) = x;
        *(void **)&tls_0[0xe28c] = (void *)entry;
        ++*(unsigned *)&tls_0[0xe288];
    }
    return entry;
}

tagSYM * __fastcall sub_100a2cf0(unsigned op, const TupleType type, Tuple *a, Tuple *b);
