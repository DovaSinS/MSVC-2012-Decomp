// Liveness helpers of the global-register pass.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dd08;

// @ 0x101c3a60 open regalloc: the build re-zeroes the return and shifts the TLS load past the callee-saved pushes
int ShouldExtendLiveness(tagBLOCK *a, tagBLOCK *b)
{
    if (!tls_dd08)
        return 0;
    unsigned long long x = *(unsigned long long *)((char *)a + 0xd0);
    unsigned long long y = *(unsigned long long *)((char *)b + 0xd0);
    return (x << 1) < y;
}
