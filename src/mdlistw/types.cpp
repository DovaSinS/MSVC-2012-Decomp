// The spelling of a type, for the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4810 open schedule: the build emits a jne-forward/fallthrough switch tree and saves esi locally; the original uses je-forward and saves esi in the prologue
char *__fastcall WvmMdGetType2(TupleType type, long value)
{
    unsigned int kind = (type.bits >> 12) & 0x1f;
    if (kind == 6 || kind == 7) {
        char *buf = getmem(0, 20);
        sprintf_s(buf, 20, g_1003b2b4, value);
        return buf;
    }
    switch (type.bits) {
    case 0x1001: return g_1001ac50;
    case 0x1002: return g_1001ac50;
    case 0x1004: return g_1001ac50;
    case 0x1008: return g_1003b2bc;
    case 0x2004: return g_1001ac50;
    case 0x2008: return g_1001ac50;
    case 0x3004: return g_1002b9f8;
    case 0x5004: return g_1003b2c0;
    case 0x5008: return g_1003b2c4;
    default:     return g_1003b2c8;
    }
}

// @ 0x101f48c0 open other: large type-name decision tree, not reproduced byte-exactly
char *__fastcall WvmMdGetType(TupleType type, long value, int flag)
{
    return WvmMdGetType2(type, value);
}
