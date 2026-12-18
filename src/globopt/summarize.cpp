// Summarising an expression into an exception-like instruction.
#include "globopt.h"

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;
extern void *g_103e7930;

unsigned char QuerySideEffectHelper(Tuple *t, unsigned char arg);
Tuple *MakeExcept(unsigned long code, TupleType type);
void AppendDst(Tuple *t, Tuple *d);
void AppendSrc(Tuple *t, Tuple *s);
void RemoveSrc(Tuple *t, Tuple *s);
void Free(Tuple *t);

// @ 0x100bd950 open layout: the original has the side-effect and volatile arms in the cold area and keeps the summary in esi; this build keeps the arms inline and uses a frame slot
Tuple *__fastcall GoptSummarizeExpression(Tuple *t, unsigned char a, unsigned char b, unsigned char *out)
{
    *out = (t->kind == 0xe);
    if (!a && !QuerySideEffectHelper(t, 1)) {
        Tuple *sum = MakeExcept(0x577, TupleType());
        Tuple *d = t->dst;
        while (d) {
            AppendDst(sum, d);
            d = d->next;
        }
        Tuple *s = t->src;
        while (s) {
            if (((1 << s->kind) & 0x18) == 0)
                AppendSrc(sum, s);
            s = s->next;
        }
        return sum;
    }

    *out = 1;
    if (!b) {
        Tuple *s = t->src;
        s = s ? (Tuple *)((tagSYM *)s->sym)->field_18 : 0;
        if (s) {
            unsigned char k = s->kind;
            if (k == 0xe || QuerySideEffectHelper(s, 1)) {
                RemoveSrc(t, s);
                Tuple *q = s->src;
                while (q) {
                    if (!(q->flags & 0x80))
                        AppendSrc(t, q);
                    q = q->next;
                }
            } else {
                if (!((tagSYM *)s->sym)->field_3c)
                    ((tagSYM *)s->sym)->field_3c = 0;
                else
                    *(int *)((char *)((Tuple *)((tagSYM *)s->sym)->field_3c)->sym + 0x1c) &= ~0x80;
            }
        }
    } else {
        QuerySideEffectHelper(t, 1);
        if (*(int *)(tls + 0x10734) == 1) {
            Tuple *p = t->src;
            p = p ? (Tuple *)((tagSYM *)p->sym)->field_18 : 0;
            if (p && (p->field_e & 8))
                a = 1;
        }
    }
    return t;
}
