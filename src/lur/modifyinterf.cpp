// LurModifyInterf: mirror a baseline loop's interference updates onto the unrolled copy.

#include "lur.h"

Tuple *__fastcall LurCorrespondingInstructionInBaseline(tagLOOP *loop, Tuple *t);
void __fastcall LurProcessIndirInterf(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *c, void *d);

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_ec40;
extern __declspec(thread) int tls_ec48;

struct MISym { char pad_0[0x24]; int field_24; char pad_28[4]; void *field_2c; };

// layout: the corresponding-instruction lookup, kind-6 pair advance and both TLS threshold tests are present, but
// the build shares the two LurProcessIndirInterf calls and the profiled original moved one into a cold block; the
// prologue also keeps esi where the original keeps ebx, and the TLS slots are loaded in the other order.
// @ 0x1008a5e0 open layout: the build shares the two LurProcessIndirInterf calls and the prologue registers differ
void __fastcall LurModifyInterf(tagLOOP *loop, Tuple *t, Tuple *baseline)
{
    for (Tuple *s = t; s; ) {
        s = s->next;
        if (!s)
            break;
        Tuple *corr = 0;
        if (baseline) {
            corr = LurCorrespondingInstructionInBaseline(loop, s);
            if (!corr)
                continue;
        }
        Tuple *a = s->src;
        Tuple *b = corr ? corr->src : 0;
        if (a && b && a->kind == 6 && b->kind == 6) {
            a = a->prev;
            b = b->prev;
        }
        if (!(s->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *x = (Tuple *)s->field_2c;
        if (!a || !b)
            continue;
        int symNum = ((MISym *)a->sym)->field_24;
        if ((char *)tls_index + 0xec40 <= (char *)symNum)
            LurProcessIndirInterf(loop, s, x, a, b);
        symNum = ((MISym *)b->sym)->field_24;
        if ((char *)tls_index + 0xec48 <= (char *)symNum)
            LurProcessIndirInterf(loop, s, x, a, b);
    }
}
