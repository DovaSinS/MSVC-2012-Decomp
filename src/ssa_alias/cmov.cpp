// Conditional-move search and validation.
#include "ssa.h"

struct CmovIndir {
    CmovIndir *next;                                    // 0x0
    Tuple *tuple;                                       // 0x4
    tagBLOCK *block;                                    // 0x8
    char pad[4];                                        // 0xc
    unsigned char flag;                                 // 0x10
};

// @ 0x1009be20 open schedule: the second record is built before the first list link is stored in the original
void SsaSearchCmovIndirs(tagFUNC *func, tagBLOCK *block, tagBLOCK *block2, Tuple *t)
{
    Tuple *operand = *(Tuple **)((char *)block2->field_20 + 0x18);
    if (!Tuple::HasBranchLabel(t))
        return;
    if (!SsaValidateCmovBlock(block2, operand))
        return;
    Tuple *dst = operand->dst;
    if (dst->kind == 6 && !(*(unsigned *)((char *)dst + 0x1c) & 0x2000)) {
        CmovIndir *rec = (CmovIndir *)getmem(MEMPOOL_14, sizeof(CmovIndir));
        rec->tuple = dst;
        rec->block = block;
        rec->flag = 0;
        rec->next = (CmovIndir *)tls_114bc;
        tls_114bc = (void **)rec;
    }
    Tuple *src = operand->src;
    if (src->kind == 6 && !(*(unsigned *)((char *)src + 0x1c) & 0x2000)) {
        CmovIndir *rec = (CmovIndir *)getmem(MEMPOOL_14, sizeof(CmovIndir));
        rec->tuple = src;
        rec->block = block;
        rec->flag = 1;
        rec->next = (CmovIndir *)tls_114bc;
        tls_114bc = (void **)rec;
    }
}

// @ 0x1009bd50 open layout: rare opcode cases live in a cold block in the original
int SsaSearchCmovs(tagFUNC *func)
{
    tls_114bc = 0;
    tagGRAPH *graph = func->graph;
    for (Tuple *t = *(Tuple **)graph; t; t = t->next) {
        unsigned op = t->opcode;
        if (op == 0x54d || (op < 0x5bb || (op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af))) {
            Tuple *def = *(Tuple **)((char *)t->field_20 + 0x18);
            if (def && def->kind == 0x11 && def->field_3c && !(def->flags & 8)) {
                Tuple *a = *(Tuple **)((char *)t + 0xc);
                Tuple *b = a ? *(Tuple **)a : 0;
                if (a && b && *(int *)b == 0) {
                    Tuple *x = *(Tuple **)((char *)a + 0xc);
                    Tuple *y = *(Tuple **)((char *)b + 0xc);
                    if (*(Tuple **)((char *)x + 0xc) == 0 && *(Tuple **)((char *)x + 0xc) == y) {
                        if (*(Tuple **)((char *)y + 0xc) && *(Tuple **)((char *)y + 0xc) == x &&
                            t->field_20 == *(unsigned *)((char *)x + 0x1c) &&
                            *(unsigned *)x == *(unsigned *)((char *)y + 0x1c)) {
                            SsaSearchCmovIndirs(func, *(tagBLOCK **)((char *)def + 0x1c), *(tagBLOCK **)((char *)def + 0x1c), t);
                        }
                    }
                }
            }
        }
    }
    return tls_114bc != 0;
}

// @ 0x1009bef0 open layout: the cold validation blocks are placed after the function in the original
int SsaValidateCmovBlock(tagBLOCK *block, Tuple *t)
{
    if (t->opcode != 0x510)
        return 0;
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (dst->kind != 6 || src->kind != 6)
        return 0;
    int count = 0;
    for (Tuple *p = *(Tuple **)((char *)block->next + 4); p != *(Tuple **)block; p = p->next) {
        if (!(p->flags & 1))
            continue;
        ++count;
        *(unsigned char *)((char *)p + 0x24) = 0;
        if (count > 10)
            return 0;
    }
    *(unsigned char *)((char *)t + 0x24) = 1;
    Tuple *a = dst->src;
    if (a && ((1u << a->kind) & 6)) {
        Tuple *d = *(Tuple **)((char *)a + 0x24);
        if (d && *(void **)((char *)d + 0x18))
            SsaVisitExpressionTree(a);
    }
    Tuple *b = src->src;
    if (b && ((1u << b->kind) & 6)) {
        Tuple *d = *(Tuple **)((char *)b + 0x24);
        if (d && *(void **)((char *)d + 0x18))
            SsaVisitExpressionTree(b);
    }
    return 1;
}
