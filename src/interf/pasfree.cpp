// Small helpers of interface sets: freeing bit-vector pairs, merging sets, nested scope lists.
#include "internal.h"

struct tagPASBVPAIR {
    unsigned field_0;
    tagBV *field_4;
    tagPASBVPAIR *next;
};

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

// The symbols a nested scope declares.
struct ScopeSymList {
    ScopeSymList *next;
    void *sym;
};

struct tagUSERSCOPELIST {
    ScopeSymList *syms;                           // the scope tuple's field_28
    tagUSERSCOPELIST *next;
};

// What a symbol starts with, kept in a hashed table.
struct tagSYMBOL {
    char pad_0[0x28];
    unsigned char hash;
};
struct InitValueRec {
    tagSYMBOL *sym;
    tagBV *bv;
    InitValueRec *next;
};
extern InitValueRec *g_103e7aa0[];               // by the symbol's hash byte

void SbvFree(tagBV *bv);
tagPAS *AddToPas(tagPAS *pas, tagSYM *sym, int flag);
char *getmem(unsigned pool, unsigned size);

// @ 0x101399c0 exact
void ItfFreePasBvPairs(tagPASBVPAIR **list)
{
    for (tagPASBVPAIR *p = *list; p; p = p->next)
        SbvFree(p->field_4);
    *list = 0;
}

// @ 0x10191a80 open frame: the original reserves a dead 4-byte slot (push ecx / pop ecx, never read); the body is the same; a local held by address, a one-element array, a struct, an unused __int64 and speed:on did not keep the slot
tagPAS *AddPasToPas(tagPAS *dst, tagPAS *src, int flag)
{
    for (; src; src = src->next)
        dst = AddToPas(dst, src->sym, 0);
    return dst;
}

// @ 0x1018af10 exact
tagUSERSCOPELIST *ItfPushNestedLocals(tagUSERSCOPELIST *list, Tuple *scope)
{
    tagUSERSCOPELIST *n = (tagUSERSCOPELIST *)getmem(8, 8);
    n->next = list;
    n->syms = (ScopeSymList *)scope->field_28;
    return n;
}

// @ 0x1018aee0 forced 0,1,7,8,10,11,2,5,3,4,9,6
int ItfSymIsInScopes(tagUSERSCOPELIST *list, tagSYM *sym)
{
    void *key = (void *)sym->field_c->field_4;
    if (!key)
        return 0;
    for (; list; list = list->next)
        for (ScopeSymList *s = list->syms; s; s = s->next)
            if (s->sym == key)
                return 1;
    return 0;
}

// @ 0x1012d380 exact
tagBV *ItfFindInitValueRec(tagSYMBOL *sym)
{
    InitValueRec *r;
    for (r = g_103e7aa0[sym->hash]; r; r = r->next)
        if (r->sym == sym)
            break;
    if (!r)
        return 0;
    return r->bv;
}
