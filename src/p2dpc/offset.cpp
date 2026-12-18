#include "fleet/p2dpc_s016.h"

extern char g_1003d9f0[];
extern char g_1003d9f4[];

// @ 0x102316e0 open regalloc: the original saves `this` with an extra push ecx at entry and reloads it after calls; the build keeps it in a register
void DPCCodeEmitter::GenOffset(Tuple *t, unsigned off)
{
    if (field_f0) {
        text.Append(g_1003d9f0);
        GenDwordOffset(t, off);
        if (field_f0)
            text.Append(g_1003d9f4);
    }
}
