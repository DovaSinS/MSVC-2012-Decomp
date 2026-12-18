// Freeing a function's use-def chains.
#include "tuple.h"

struct tagFUNC;

enum tagMEMPOOL { POOL_LGO_DUCHAIN = 8 };
void __fastcall freemem(tagMEMPOOL pool);

struct DUChains {
    int field_0;
    int field_4;
};
extern __declspec(thread) DUChains tls_ed10;

// @ 0x1007ba90 exact
void __fastcall LgoFreeDUChains(tagFUNC *func)
{
    freemem(POOL_LGO_DUCHAIN);
    tls_ed10.field_0 = 0;
    tls_ed10.field_4 = 0;
}
