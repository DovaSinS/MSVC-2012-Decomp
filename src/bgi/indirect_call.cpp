// Instrumenting indirect calls through library helpers.
#include "fleet/bgi_s029.h"

// @ 0x101c7700 open frame: the original pushes the TupleType stack argument through ecx=esp and passes InsertBefore as the callback; the build pushes it directly and drops the callback to zero because of a calling-convention mismatch
Tuple *__fastcall InsertIndirectCallCheckLib(tagFUNC *fn, Tuple *t, Tuple *src)
{
    tagSYMBOL *entry = libentry(g_10027e9c, 0, 0);
    Tuple *code = MakeCodeAddr(0x505, entry);
    Tuple *call = MakeCall(0x545, *(TupleType *)&g_103e79a8, code, src, (Tuple *)0, 4, InsertBefore);
    TupleType ty = *(TupleType *)((char *)t + 0x10);
    Tuple *result = MakeTmpUnary(0x50d, ty, t, InsertBefore);
    AppendSrc(call, result->src);
    return result;
}
