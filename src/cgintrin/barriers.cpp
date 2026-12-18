// Intrinsics that expand into instructions carrying a set of memory locations (PAS).
#include "fleet/decls_s032.h"

// @ 0x1024dfa0 open other: the original uses a TLS block offset with an extra +8 that an extern thread variable cannot express
Tuple *CgiReadBarrier(Tuple *instr)
{
    if (tls_dcfc == 0 && FWvmSafe == 0) {
        Tuple *t = MakeExcept(0x577);
        AppendDst(t, instr->dst);
        InsertAfter(instr, t);
        return t;
    }
    return instr->next;
}

// @ 0x1024fcb0 open other: the original uses a TLS block offset with an extra +8 that an extern thread variable cannot express
Tuple *CgiWriteBarrier(Tuple *instr)
{
    if (tls_dcfc == 0 && FWvmSafe == 0) {
        Tuple *t = MakeExcept(0x577);
        AppendSrc(t, instr->src);
        InsertAfter(instr, t);
        return t;
    }
    return instr->next;
}
