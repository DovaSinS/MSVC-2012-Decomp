#include "fleet/p2dpc_s016.h"

extern char g_1001d694[];
extern char g_1001b198[];

// @ 0x10232c30 open regalloc: the original spills `this` with push ecx / pop ecx; the build keeps it in esi only
void DPCCodeEmitter::GenSymName(tagSYM *s, int a)
{
    text.Append(g_1001d694);
    text.Append(s->bv);
    if (a)
        text.Append(g_1001b198);
}
