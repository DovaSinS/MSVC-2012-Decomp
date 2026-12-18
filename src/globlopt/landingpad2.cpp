// Second phase of optimizing a landing pad: rebuild the available set over a range.
#include "tuple.h"

struct tagBV {
    char pad[4];
    unsigned char field_4;
};
enum tagMEMPOOL;
struct tagFUNC {
    char pad[0x1c];
    Tuple *first;
    Tuple *last;
    char pad2[0x2c];
    tagBV *field_50;
};
struct tagLOOP {
    char pad[0x10];
    tagFUNC *func;
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
void __fastcall GoptUpdateAvail(Tuple *t, int arg);
void __fastcall GoptOptimizeExpressionRange(Tuple *first, Tuple *last, tagFUNC *func);

extern __declspec(thread) tagBV *tls_de08;

// @ 0x101a65e0 open schedule: the original keeps the TLS base in edi, the start in esi and the end in ebx; the build reloads the base and rotates the loop into a bottom test.
void __fastcall LoptOptimizeLandingPadRange(Tuple *first, Tuple *last, tagLOOP *loop, tagFUNC *func)
{
    tagFUNC *f = loop->func;
    tls_de08 = f->field_50;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    bv->field_4 = 9;
    SbvCopy(bv, f->field_50);
    tls_de08 = bv;
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            GoptCopyPropagation(t);
            GoptUpdateAvail(t, 0);
        }
    }
    SbvFree(tls_de08);
    GoptOptimizeExpressionRange(first, last, func);
}
