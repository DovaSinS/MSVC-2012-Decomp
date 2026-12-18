// Whether one tuple kills another, and the parameter-based leaf-helper search.
#include "fleet/tuple_s012.h"

struct tagSYM;

extern int __fastcall QueryCallSideEffect(Tuple *t);
extern tagSYM *__fastcall FindDefSymBBLimited(Tuple *t, int limit);
extern Tuple *__fastcall GetCandidateEntry(Tuple *t);
extern int g_100846e4[];
extern void *g_100846d8[];

// @ 0x100bb710 open layout: the profiled rare blocks are moved to the cold area; the reference walk and kind tests do not match byte-exactly
int __fastcall InstrKills(Tuple *a, Tuple *b)
{
    unsigned char k = b->kind;
    if (a->kind != k)
        return 0;
    if (k == 0x12 || k == 0xe) {
        Tuple *p = a->dst;
        while (p) {
            if (p->kind == k)
                return 1;
            if (p->kind != 6)
                return 0;
            p = p->next;
        }
        return QueryCallSideEffect(a) != 0;
    }
    Tuple *p = a->dst;
    while (p) {
        if (p->kind == k) {
            Tuple *q = p->dst;
            if (q == a->dst)
                return 1;
            if (!q)
                return 0;
            if (q->kind == k)
                return 1;
            p = q;
            continue;
        }
        if (p->kind != 6) {
            p = p->dst;
            continue;
        }
        if ((p->flags & 2) != 0)
            return 1;
        unsigned char s = p->kind;
        if (s == 5 || s == 4 || s == 3 || s == 6)
            return 1;
        return QueryCallSideEffect(p) != 0;
    }
    return 0;
}

// @ 0x10084600 open other: the opcode dispatch table and the two recursive helper calls do not match byte-exactly
int __fastcall InlParamBasedLeafHelper(Tuple *t, Tuple *other, tagSYM **sym, int *flag)
{
    *flag = 0;
    if (((1u << (t->kind & 0x1f)) & 6) == 0)
        return 0;
    Tuple *d = t->dst;
    if (d && d->kind == 5)
        return 0;
    Tuple *leaf = d;
    if (((1u << (d->kind & 0x1f)) & 6) != 0 && !*(Tuple **)((char *)d + 0x18))
        leaf = *(Tuple **)((char *)d + 0x18);
    tagSYM *s = FindDefSymBBLimited(leaf, 0);
    if (!s)
        return 0;
    unsigned op = *(unsigned *)((char *)s + 8);
    if (op < 0x5f0 || op - 0x5f0 > 0x27)
        return 0;
    switch (g_100846e4[op - 0x5f0]) {
    case 0: {
        Tuple *sub = *(Tuple **)((char *)s + 0x30);
        return InlParamBasedLeafHelper(sub, other, sym, flag);
    }
    case 1: {
        Tuple *sub = *(Tuple **)((char *)s + 0x30);
        int a = InlParamBasedLeafHelper(sub, other, sym, flag);
        if (!a)
            return 0;
        return InlParamBasedLeafHelper(sub, other, sym, flag) ? 1 : 0;
    }
    case 2: {
        if (!*sym)
            *sym = (tagSYM *)s;
        *flag = (int)leaf;
        return (int)leaf;
    }
    case 3: {
        unsigned char c = t->kind;
        return c == 7 || c == 8 ? 0 : 0;
    }
    default:
        return 0;
    }
}
