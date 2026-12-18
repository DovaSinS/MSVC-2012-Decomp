// Hash-table rebuild and rehash helpers of the global optimiser.
#include "globopt.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcbc;         // line of the instruction being rebuilt
extern __declspec(thread) int tls_dcb0;         // that line plus the function's base
extern __declspec(thread) unsigned char tls_de61;

struct RbSym {
    char pad_0[0x18];
    void *field_18;
    void *field_1c;
};

struct RbHead {
    char pad_0[0x1c];
    Tuple *first;
};

struct RbTail {
    char pad_0[0x20];
    Tuple *sentinel;
};

struct RbFuncFields {
    RbHead *head;
    RbTail *tail;
};

struct tagFUNC {
    char pad_0[8];
    RbFuncFields *field_8;
    char pad_c[0x3c];
    int field_48;
};

struct RbUsePos { char pad_0[4]; };

void GoptRehashLexicalHelper(Tuple *t, unsigned char a, int b, int c, int d);
unsigned char GoptLocalForwardCopyPropagation(Tuple *t);
Tuple *FindUse(Tuple *t, RbUsePos *out);

// @ 0x100a6240 open other: the profiled build keeps `and eax,6` (this compiler emits `test al,6`), keeps ebx/edi live across the loop (this build spills fn to [ebp-4]) and does not tail-merge the three opcode branches
void GoptRebuildHashTable(tagFUNC *fn)
{
    Tuple *t;
    for (t = fn->field_8->head->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            Tuple *d = t->dst;
            if (d && ((1 << d->kind) & 6))
                ((RbSym *)d->sym)->field_1c = 0;
        }
    }

    Tuple *end = fn->field_8->tail->sentinel;
    t = fn->field_8->head->first->next;
    if (t == end) {
        tls_de61 = 0;
        return;
    }
    for (;;) {
        Tuple *next = t->next;
        int skip = 0;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = t->line + fn->field_48;
            if (t->opcode == 0x510 || t->opcode == 0x53d || t->kind == 0x10)
                ;
            else
                GoptRehashLexicalHelper(t, 1, 0, 1, 0);
        } else {
            Tuple *d = t->dst;
            if (((1u << d->kind) & 6) && ((RbSym *)d->sym)->field_18) {
                if (GoptLocalForwardCopyPropagation(t))
                    skip = 1;
            }
            if (!skip) {
                RbUsePos pos;
                Tuple *u = FindUse(t, &pos);
                if (u->kind == 0x10)
                    skip = 1;
                else
                    t = (Tuple *)((RbSym *)t->src->sym)->field_18;
            }
        }
        t = next;
        if (t == end)
            break;
    }
    tls_de61 = 0;
}
