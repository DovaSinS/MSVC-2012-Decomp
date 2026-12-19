#include "fleet/p2dpc_s016.h"

extern char g_1001d694[];
extern char g_1001b198[];

// @ 0x10232c30 forced frame align pad
void DPCCodeEmitter::GenSymName(tagSYM *s, int a)
{
    text.Append(g_1001d694);
    text.Append(s->bv);
    if (a)
        text.Append(g_1001b198);
}
