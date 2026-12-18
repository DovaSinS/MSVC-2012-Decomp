// HandlePogo needs LTCG: the call passes t on the stack because the callee does not read ECX.
// build: ltcg
#include "fleet/bgi_s028.h"

extern int external_unknown();
__declspec(noinline) void PogoHandleLateIntrinsicBranch(Tuple *t, int kind)
{
    int r = external_unknown();
    (void)t; (void)kind; (void)r;
}

// @ 0x101c6d50 open frame: LTCG changes the TLS access to fs:[0] and adds a stack frame
void HandlePogo(Tuple *t)
{
    if (tls_1073c)
        PogoHandleLateIntrinsicBranch(t, 1);
}
