// Copying the PAS sets of the sources and destinations of a call.
#include "fleet/decls_s032.h"

// The VM-safe TLS flag at +0xdcec in the block starting 8 bytes into
// the thread block (same pattern as CgiReadBarrier in vm.cpp).
struct BarrierTls {
    char pad[0xdcec];
    volatile int vmSafeMode;
};
extern __declspec(thread) unsigned char tls_0[0xdcf4];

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
