// Sorting constant comparisons so that the same constant is compared first.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;

int CmpLeafs(Tuple *a, Tuple *b);
Tuple *FindUseSym(tagSYM *sym, int *pos);
unsigned char GCAddIsInteriorPointer(Tuple *t, void *ctx);
void SwapSrcs(Tuple *t);
void MoveAfter(Tuple *where, Tuple *t);
void UnlinkSrc(Tuple *t, Tuple *s);
void AppendSrc(Tuple *t, Tuple *s);

struct RcFunc {
    char pad_0[8];
    struct RcGraph *graph;
    char pad_c[0x3c];
    int line_base;
};
struct RcGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};

// @ 0x10185ba0 open schedule: the original's comparison and move arms sit in the cold area and it keeps the two candidate leaves in edi/ebx; this build leaves them inline and reloads the saved instruction
void __fastcall GoptSortRegionConstants(tagFUNC *fn)
{
    RcGraph *g = *(RcGraph **)((char *)fn + 8);
    if (!g || !g->first)
        return;
    Tuple *end = *(Tuple **)((char *)g->last + 0x20);
    Tuple *t = (*(Tuple **)((char *)g->first + 0x1c))->next;
    if (!t || t == end)
        return;

    while (t && t != end) {
        if (t->opcode != 0x52c) {
            t = t->next;
            continue;
        }
        if (t->condition == 0x12) {
            t = t->next;
            continue;
        }
        Tuple *d = t->dst;
        if (!d || (((1 << d->kind) & 6) == 0) || !((tagSYM *)d->sym)->field_18) {
            t = t->next;
            continue;
        }
        tls[0xdcbc] = (unsigned char)t->line;
        tls[0xdcbd] = (unsigned char)(t->line >> 8);
        if (t->line)
            *(int *)(tls + 0xdcb0) = t->line + *(int *)((char *)fn + 0x48);

        int pos = 0;
        Tuple *u = FindUseSym((tagSYM *)d->sym, &pos);
        if (!u || u->opcode != 0x52c) {
            t = t->next;
            continue;
        }

        Tuple *a = t->src;
        Tuple *b = u->src;
        if (CmpLeafs(a, b)) {
            t = t->next;
            continue;
        }
        Tuple *da = a ? (Tuple *)a->field_24 : 0;
        Tuple *db = b ? (Tuple *)b->field_24 : 0;
        unsigned ea = da ? ((tagSYM *)da)->bits >> 17 : 0;
        unsigned eb = db ? ((tagSYM *)db)->bits >> 17 : 0;
        unsigned ec = a ? *(unsigned *)((char *)a + 0x1c) >> 17 : 0;
        if ((ec & 1) == 0) {
            t = t->next;
            continue;
        }
        if ((ea & 1) && !(eb & 1) && a->kind == 2) {
            /* a is already the interior pointer */
        } else if (!(ea & 1) && (eb & 1) && b->kind == 2) {
            SwapSrcs(t);
        } else {
            t = t->next;
            continue;
        }
        if (GCAddIsInteriorPointer(da, 0)) {
            t = t->next;
            continue;
        }
        UnlinkSrc(t, a);
        UnlinkSrc(u, b);
        AppendSrc(t, b);
        AppendSrc(u, a);
        *(int *)((char *)t->dst + 0x1c) |= 0x20000;
        *(int *)((char *)u->dst + 0x1c) |= 0x20000;
        t = t->next;
    }
}
