// The name of the storage directive that goes with a symbol's storage class.
#include "fleet/mdlistw_s058.h"

// @ 0x101f47d0 exact
char *__fastcall WvmMdGetSymStorageSz(int storage)
{
    switch (storage) {
    case 8: return g_1003ae6c;
    case 4: return g_1003ae64;
    case 2: return g_1003ae5c;
    case 1: return g_1003ae54;
    default:
        assert(g_1003b0c0, 0x3a2);
    }
}
