// Symbols marked as used unaliased globals or as restrict user variables.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagBV *tls_ec00;              // symbols of the set
extern __declspec(thread) tagBV *tls_ebf8;              // symbols of the second set

struct tagSYMBOL {
    int field_0;
    tagSYMBOL *field_4;
};

struct GlobalNode {
    GlobalNode *next;                                   // +0
    tagSYMBOL *sym;                                     // +4
};

extern __declspec(thread) GlobalNode *tls_ebe4;         // used unaliased globals
extern __declspec(thread) GlobalNode *tls_ebe8;         // restrict user variables

void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10047db0 open frame: the original reserves a dead 4-byte slot (push ecx / pop ecx) and makes two calls; the build tail-jumps to SbvSetBit at the end
void __fastcall ItfMakeSymSet(unsigned sym)
{
    tagBV *bv = tls_ec00;
    if (bv)
        SbvSetBit(bv, (unsigned long)sym);
    bv = tls_ebf8;
    if (bv)
        SbvSetBit(bv, (unsigned long)sym);
}

// @ 0x10193bd0 forced 0,1,4,5,7,8,2,3,6
int __fastcall IsUsedUnaliasedGlobal(tagSYMBOL *sym)
{
    if (!sym)
        return 0;
    for (GlobalNode *p = tls_ebe4; p; p = p->next)
        if (sym == p->sym->field_4)
            return 1;
    return 0;
}

// @ 0x10197890 forced 0,1,4,5,2,3,7,8,6
int __fastcall IsKnownRestrictUserVar(tagSYMBOL *sym)
{
    if (!sym)
        return 0;
    for (GlobalNode *p = tls_ebe8; p; p = p->next)
        if (sym == p->sym->field_4)
            return 1;
    return 0;
}

// @ 0x101a9380 exact
void __fastcall AddUsedUnaliasedGlobal(tagSYM *sym)
{
    GlobalNode *node = (GlobalNode *)getmem(8, 8);
    node->next = tls_ebe4;
    node->sym = (tagSYMBOL *)sym;
    tls_ebe4 = node;
}

// @ 0x1019a850 exact
void __fastcall AddRestrictUserVar(tagSYM *sym)
{
    GlobalNode *node = (GlobalNode *)getmem(8, 8);
    node->next = tls_ebe8;
    node->sym = (tagSYMBOL *)sym;
    tls_ebe8 = node;
}
