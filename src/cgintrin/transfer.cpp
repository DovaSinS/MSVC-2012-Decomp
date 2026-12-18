// Copying the PAS sets of the sources and destinations of a call.
#include "fleet/decls_s032.h"

// @ 0x1024f1c0 open regalloc: the original keeps the list pointer in esi across the Copy/AppendDst pair
void CgiTransferDestinationPAS(Tuple *to, Tuple *from)
{
    if (tls_dcfc != 0 || FWvmSafe != 0)
        return;
    for (Tuple *t = from->dst; t != 0; t = t->next) {
        if (t->kind == 0xb)
            AppendDst(to, Copy(t, 0));
    }
}

// @ 0x1024f240 open regalloc: the original keeps the list pointer in esi across the Copy/AppendSrc pair
void CgiTransferSourcePAS(Tuple *to, Tuple *from)
{
    if (tls_dcfc != 0 || FWvmSafe != 0)
        return;
    for (Tuple *t = from->src; t != 0; t = t->next) {
        if (t->kind == 0xb)
            AppendSrc(to, Copy(t, 0));
    }
}
