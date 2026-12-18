// Removing a symbol's aliases from the bit vectors that track killed expressions.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    void *field_c;                                  // 0x0c
    char pad_10[0x18];
    unsigned field_28;                              // 0x28
};

struct tagBV;
extern void __fastcall SbvMinus(tagBV *dst, tagBV *src);
extern void __fastcall SbvOr(tagBV *dst, tagBV *src);

struct AliasList { char pad_0[4]; tagSYM *first; };
struct AliasEntry {
    AliasEntry *next;                               // 0x00
    tagSYM *sym;                                    // 0x04
    char pad_8[4];                                  // 0x08
    unsigned index;                                 // 0x0c
};

extern __declspec(thread) unsigned char tls_0[0xe300];

// @ 0x1018ffa0 open layout: the original moves the alias-chain advance and the zero-index case into cold blocks after the return; the build keeps them inline
void __fastcall GoptKillAliasesSym(tagSYM *sym)
{
    tagSYM *alias = ((AliasList *)sym->field_c)->first;
    AliasEntry *e = *(AliasEntry **)&tls_0[0x858 + (alias->field_28 & 0x3ff) * 4];
    while (e && e->sym != alias)
        e = e->next;
    unsigned index = e ? e->index : 0;
    tagBV *bv = (*(tagBV ***)&tls_0[0xe294])[index];
    SbvMinus(*(tagBV **)&tls_0[0xde08], bv);
    if (*(tagBV **)&tls_0[0xde0c])
        SbvOr(*(tagBV **)&tls_0[0xde0c], bv);
}
