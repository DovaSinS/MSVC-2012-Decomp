// Constant induction-variable queries of the loop unroller (lur.obj).
#include "lur.h"

// @ 0x10089d40 open  regalloc: original keeps the out pointer in esi and the second source in edx; this build keeps the second source in esi and out in edi
__int64 __fastcall LurObtainConstIvInc(Tuple *t, Tuple **out)
{
    Tuple **result = out;
    Tuple *a = t->src;
    Tuple *b = a->next;
    if (a->kind == 7) {
        __int64 v = *(__int64 *)&a->field_28;
        *result = a;
        return v;
    }
    if (b->kind == 7) {
        __int64 v = *(__int64 *)&b->field_28;
        *result = b;
        return v;
    }
    return 0;
}
