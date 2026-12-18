// Termination of a lowering pass.
#include "fleet/lowerw_s007.h"

enum tagMEMPOOL { MEMPOOL_NINE = 9 };

void __fastcall LoClearWarnBVs();
void __fastcall freemem(tagMEMPOOL);
void __fastcall FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);

extern "C" int tls_index;
extern "C" __declspec(thread) Tuple *tls_12434;
extern "C" __declspec(thread) Tuple *tls_12438;
extern "C" __declspec(thread) int tls_12428;

// @ 0x101ae2e0 open frame: C-linkage thread-local access goes through fs:[0] and loads __tls_index after
// the table pointer, where the original reads fs:[0x2c] and __tls_index first; the compiler also homes the
// function in ESI and the thread block in EDI, the reverse of the original.
void __fastcall WvmLoTerm(tagFUNC *func)
{
    LoClearWarnBVs();
    freemem(MEMPOOL_NINE);
    unsigned flags = *(unsigned *)((char *)func + 0xe4);
    void *mod = *(void **)((char *)func + 8);
    void *list = *(void **)((char *)mod + 0x1c);
    int flowFlags = (flags & 0x80000) ? -1 : 3;
    FgBuildNullFlowGraph(func, tls_12434, tls_12438, flowFlags);
    tls_12434 = 0;
    tls_12438 = 0;
    tls_12428 = 1;
    Tuple::FreeList((Tuple *)list);
    tls_12428 = 0;
}
