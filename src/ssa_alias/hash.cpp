// Symbol-address and indirect-base hash functions.
#include "ssa.h"

// @ 0x1017bb50 open layout: the insertion path is placed after the early-exit blocks; the build keeps it in line
int SsaOptHshSymAddr(Tuple *t)
{
    unsigned key;
    if (t->kind == 4) {
        key = (unsigned)((SymOperand *)t->field_24)->value;
    } else {
        SymOperand *operand = (SymOperand *)t->field_24;
        key = ((tagSYM *)operand->sym)->field_20 + operand->value;
    }
    unsigned bucket = key % 0xd3;
    HshEntry *e = tls_11494[bucket];
    while (e) {
        Tuple *cand = e->tuple;
        if (((1u << cand->kind) & 0x18) && SsaCmpTupleTrees(t, cand))
            return e->value;
        e = e->next;
    }
    HshEntry *fresh = (HshEntry *)getmem(MEMPOOL_17, sizeof(HshEntry));
    ++tls_114a4;
    fresh->value = tls_114a4;
    fresh->tuple = t;
    fresh->next = tls_11494[bucket];
    tls_11494[bucket] = fresh;
    return tls_114a4;
}

// @ 0x1017c2b0 open layout: rare blocks are moved into the cold area, this build keeps them in line
int SsaOptBucketIndirBase(Tuple *t)
{
    Tuple *p = t;
    if (((1u << t->kind) & 6) && t->field_24) {
        Tuple *base = (Tuple *)t->field_24;
        if (base->prev && base->prev->src) {
            Tuple *src = base->prev->src;
            if (src->kind != 0xa && src->kind != 0xb)
                p = src;
        }
    }
    for (;;) {
        if (p->kind == 6)
            return SsaDetermineIndirBucket(p);
        if (((1u << p->kind) & 6) == 0)
            return SsaOptHshLeaf(p);
        if (p->kind == 1) {
            Tuple *operand = (Tuple *)p->field_28;
            if (operand && operand->kind == 1 && ((tagSYM *)operand->field_28)->kind == 1)
                return SsaDetermineIndirBucket(p);
            return SsaOptHshLeaf(p);
        }
        Tuple *prev = p->prev;
        if (!prev)
            return SsaOptHshLeaf(p);
        if (prev->flags & 1) {
            if (((unsigned)prev->field_14 & 3) == 2) {
                Tuple *def = SsaDeriveLvalDef(prev, 0);
                return (int)tls_11488[def->field_14 >> 2];
            }
            return (int)tls_11488[prev->field_14 >> 2];
        }
        if ((1u << p->kind) & 0x60)
            return SsaOptHshLeaf(p);
        return SsaDetermineIndirBucket(p);
    }
}
