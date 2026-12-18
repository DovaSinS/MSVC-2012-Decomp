// Bit-pattern computation for memory types.
#include "fleet/bgi_s029.h"

// @ 0x101c4fb0 open other: the 64-bit shifts of the stack-passed value are done in place with shrd/sar and [ebp+0xc] as scratch; the build uses two extra callee-saved registers and a wider epilogue
unsigned __int64 __fastcall BitPattern(__int64 value, MemoryType mt, int n)
{
    if (n == 0) {
        if (mt == MT_ONE) {
            unsigned lo = *(unsigned *)&value, hi = *((unsigned *)&value + 1);
            *(unsigned *)&value = lo >> 3 | hi << 29;
            *((unsigned *)&value + 1) = hi >> 3;
            return value >> 3;
        }
        if (mt == MT_TWO) {
            unsigned lo = *(unsigned *)&value, hi = *((unsigned *)&value + 1);
            *(unsigned *)&value = lo >> 3 | hi << 29;
            *((unsigned *)&value + 1) = hi >> 3;
            return ((unsigned __int64)hi >> 3) + (value & 0xFFFFFFFF ? (1ull << 32) : 0) + 1;
        }
    }
    int bits = CeilDiv((int)value, n) + (mt == 0 ? 0 : 1);
    return ~((unsigned __int64)0xffffffff << bits);
}
