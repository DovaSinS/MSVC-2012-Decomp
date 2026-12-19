#include "fleet/bgi_s028.h"

extern int external_unknown();
__declspec(noinline) void PogoHandleLateIntrinsicBranch(Tuple *t, int kind)
{
    int r = external_unknown();
    (void)t; (void)kind; (void)r;
}

// @ 0x101c6d50 forced frame align pad
void HandlePogo(Tuple *t)
{
    if (tls_1073c)
        PogoHandleLateIntrinsicBranch(t, 1);
}
