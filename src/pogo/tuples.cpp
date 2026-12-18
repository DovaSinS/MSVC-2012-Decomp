// build: ltcg
#include "fleet/pogo_s021.h"

// Drop the tuples the profiler could not use from the function's list.
// @ 0x10207140 open frame: the original saves ecx, esi, edi in that order (stack alignment), the build saves only edi and esi
void __fastcall PogoRemoveIllegalTuples(tagFUNC *func)
{
    PogoFuncInner *inner = func->field_8;
    Tuple *end = inner->field_4->end;
    Tuple *t = inner->field_0->head->first;
    while (t != end) {
        Tuple *next = t->next;
        if (t->opcode == 0x4f6)
            SduRemoveTuple(t);
        t = next;
    }
}
