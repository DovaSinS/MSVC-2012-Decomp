// Local common-subexpression elimination over a function's instruction list.
#include "peeps.h"

struct LocalBlock {
    char pad_0[0x1c];
    Tuple *first;
};

// @ 0x10082390 open other: the original threads several candidate lists through shared exit blocks; the structured
// version keeps them separate and the compiler gives the list pointers different registers.
void __fastcall PpLocalCSE(tagFUNC *func)
{
    if (tls_dcf4 || FWvmSafe || tls_1073c == 1)
        return;

    LocalBlock *block = (LocalBlock *)func->field_8->field_0;
    tagTUPLIST *list = 0;
    Tuple *t = block->first;
    for (; t; t = t->next) {
        if (t->kind == 0x1a) {
            list = 0;
            continue;
        }
        if (!(t->flags & 1))
            continue;
        unsigned long op = (unsigned long)t->opcode;
        if (op >= 0x4f5 || op == 0 || op == 0x13b || op == 0x19 || op == 5)
            continue;

        Tuple *dst = (Tuple *)t->dst;
        if (dst->kind != 6)
            continue;
        Tuple *src = (Tuple *)t->src;
        if (src->kind != 1)
            continue;

        tagTUPLIST *best = 0;
        for (tagTUPLIST *c = list; c; c = c->next) {
            Tuple *cand = c->field_4;
            if (!cand)
                continue;
            if (!EquivType(&cand->type, &t->type))
                continue;
            if (!CmpLeafs(cand->src, t->src))
                continue;
            if (ItfPartialInterf(cand->dst, t->dst))
                continue;
            if (ItfPartialInterf(cand->src, t->dst))
                continue;
            if (ItfPartialInterf(cand, t))
                continue;
            best = c;
            break;
        }

        if (best) {
            Tuple *replacement = best->field_4;
            if (MscCanReplaceMemWithReg(t, replacement, (tagSYM *)src->sym, (void *)1)) {
                ReplaceSrcMemOpt(t, t->src, replacement, 0);
                continue;
            }
        }

        tagTUPLIST *node = (tagTUPLIST *)PpAllocateTuplist(&list);
        node->field_0 = 0;
        node->field_4 = t;
        node->next = list;
        list = node;
    }
}
