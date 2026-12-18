#include "fleet/ncolor_s003.h"

struct tagBV;
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;
    char field_24[0x78];
    tagBV *dominators;
    tagBV *postDominators;
    int field_a4;
    tagBV *reaching;
};

extern __declspec(thread) tagBLOCK **tls_f64c;
unsigned char FbvTestBit(tagBV *bits, unsigned long bit);

// @ 0x100c6ce0 exact
int NColBlDominatesBl(unsigned a, unsigned b)
{
    return FbvTestBit(tls_f64c[b]->dominators, a);
}

// @ 0x100720b0 exact
int NColBlPostDominatesBl(unsigned a, unsigned b)
{
    return FbvTestBit(tls_f64c[b]->postDominators, a);
}

// @ 0x100ca040 exact
int NColBlReachesBl(unsigned a, unsigned b)
{
    return FbvTestBit(tls_f64c[b]->reaching, a);
}

struct tagNCOLBLOCKDATA {
    char field_0[0x24];
    unsigned start;
    char field_28[12];
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;
    unsigned end;
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x100c8ec0 exact
int NColRegAvailAtExit(tagSYM *reg, unsigned block)
{
    unsigned exit = tls_f648[block + 1].start - 1;
    return NColFindFirstOverlappingAvailRegion(reg, exit, exit) != 0;
}

// @ 0x10185080 forced 0,4,1,2,6,8,5,7,3
int NColUsesOnlyConsts(Tuple *t)
{
    for (Tuple *src = t->src; src; src = src->next) {
        unsigned char kind = src->kind;
        if (kind != 7 && !((1u << kind) & 0x18))
            return 0;
    }
    return t->opcode != 0x577;
}

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

char *getmem(unsigned pool, unsigned size);

// @ 0x10186f70 open schedule: the build hoists the first link load before the loop and reloads at the bottom; the original loads once at the loop head
void NColInsertInNumList(tagNCOLTUPNUMLIST **link, unsigned position)
{
    tagNCOLTUPNUMLIST *current;
    while ((current = *link) != 0 && position > current->position)
        link = &current->next;
    tagNCOLTUPNUMLIST *item = (tagNCOLTUPNUMLIST *)getmem(8, sizeof(tagNCOLTUPNUMLIST));
    item->position = position;
    item->next = *link;
    *link = item;
}

struct tagNCOLDDSSYM {
    char field_0[12];
    tagNCOLDDSSYM *next;
};

extern __declspec(thread) tagNCOLDDSSYM tls_f6bc; // sentinel
extern __declspec(thread) tagNCOLDDSSYM *tls_f6cc;

// @ 0x1017aec0 exact
void NColDdsDeleteListItem(tagNCOLDDSSYM *item)
{
    tagNCOLDDSSYM **link = &tls_f6cc;
    tagNCOLDDSSYM *current;
    while ((current = *link) != &tls_f6bc && current != item)
        link = &current->next;
    if (current != &tls_f6bc)
        *link = current->next;
}

Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);

// @ 0x101b44a0 open frame: the original reserves an extra stack word across both calls
void NColFoldAppearOnList(Tuple *def, Tuple *list, tagSYM *reg, Tuple *use)
{
    NColMdFoldDef(def, NColFindAppearOnList(list, reg), use);
}
