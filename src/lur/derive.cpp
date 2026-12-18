// Deriving the final value of a loop-carried variable (lur.obj).
#include "tuple.h"

struct tagLOOP;

Tuple *__fastcall LurDemandDrivenConstProp(Tuple *t, __int64 *a, int *b);

// @ 0x10089ee0 open layout: the profiled build schedules the kind test ahead of the two zero stores, puts the kind-7 body at the end (je forward) and has a one-slot frame (push ecx/pop ecx); this compiler keeps the test after the stores and places that body on the fall-through path
Tuple *__fastcall LurDeriveFinal(tagLOOP *loop, Tuple *t, __int64 *a, int *b)
{
    *a = 0;
    *b = 0;
    if (t->kind == 7) {
        *a = *(__int64 *)((char *)t + 0x28);
        *b = 1;
        return t;
    }
    Tuple *derived = LurDemandDrivenConstProp(t, a, b);
    return derived ? derived : t;
}
