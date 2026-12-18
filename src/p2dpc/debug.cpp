#include "fleet/p2dpc_s016.h"

// ?InDPStubProcessing@@YIHXZ (0x100a3f60): __fastcall free function, unsigned return.
int __fastcall InDPStubProcessing();

extern __declspec(thread) int tls_dccc;

enum DPCDebugFlags { kDebugFlag = 0x1000 };
struct DPCDebugState {
    char pad[0x394];
    volatile int flags;
};

// @ 0x10234830 open schedule: the original tests the flags word directly with test [eax+0x394],0x1000; the build uses mov/shr/and
// rebuilt
int IsDPDebugInfoGenerationEnabled()
{
    if (InDPStubProcessing()) {
    } else
        return 0;
    void *tls = *(void **)(char *)&tls_dccc;
    void **p = *(void ***)tls;
    DPCDebugState *state = *(DPCDebugState **)((char *)p + 8);
    switch (state->flags & kDebugFlag) {
    case 0: return 0;
    default: return 1;
    }
}
