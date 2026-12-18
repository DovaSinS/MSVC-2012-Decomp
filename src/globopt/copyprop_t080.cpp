// Copy propagation: which expressions can be copied into which.
#include "globopt.h"

extern int tls_index;
extern __declspec(thread) unsigned char tls[0xe000];

Tuple *FindUseSym(tagSYM *sym, int *pos);
Tuple *GoptListRemove(Tuple *list, Tuple *item);
void SymFree(tagSYM *sym);
void ChangeLeafType(Tuple *t, void *type);
void ReplaceAndUnlinkSrc(Tuple *t, Tuple *src, Tuple *with);

extern int IMetaIsByRefOrPinned(tagCORSIG *sig);
extern int IMetaIsPtrOrByRef(tagCORSIG *sig);
extern int FWvmSafe;

unsigned char GoptWvmCanCopyProp(Tuple *t, Tuple *src);

unsigned char GoptWvmCanCopyPropInto(Tuple *t, Tuple *src);

unsigned char GoptWvmCanCopyPropValue(tagSYM *a, tagSYM *b, Tuple *t);

// @ 0x100624b0 open frame: the original aligns the stack to eight bytes and keeps the instruction and its operands in registers throughout; this build uses its own spills and cannot reproduce the cold-area layout
unsigned char __fastcall GoptLocalForwardCopyPropagation(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (((1 << dst->kind) & 6) == 0)
        return 0;
    if (((tagSYM *)dst->sym)->field_18)
        return 0;

    int pos = 0;
    Tuple *use = FindUseSym((tagSYM *)dst->sym, &pos);
    Tuple *next = t->next;
    if (!next) {
        next = t;
        while (next && next->kind != 0x19)
            next = next->prev;
        next = next ? next->next : 0;
    }
    if (next && (next->flags & TUPLE_IS_INSTR)) {
        if (next->kind == 0x19)
            next = next->next;
    }
    if (!use || use->kind == 0x19)
        return 0;

    if (!GoptWvmCanCopyProp(use, t))
        return 0;
    if (!GoptWvmCanCopyPropValue((tagSYM *)dst->sym, (tagSYM *)src->sym, t))
        return 0;
    if (!GoptWvmCanCopyPropInto(next, src))
        return 0;

    unsigned char sk = src->kind;
    if (sk == 1) {
        if (src != src->dst)
            return 0;
        if (src->sym != dst->sym)
            return 0;
        if (*(void **)((char *)src->sym + 0xc) != src->sym)
            return 0;
        if (src->flags & 0x80) {
            ChangeLeafType(use, &src->type);
        } else {
            if (*(int *)(tls + 0x123f4))
                return 0;
            ReplaceAndUnlinkSrc(use, src, src);
            Tuple::Free(t);
            if (!((tagSYM *)dst->sym)->field_3c && !*(int *)((char *)dst->sym + 0x48))
                SymFree((tagSYM *)dst->sym);
            return 1;
        }
    } else if (sk == 2) {
        ReplaceAndUnlinkSrc(use, src, src);
        Tuple::Free(t);
        return 1;
    }
    return 0;
}
