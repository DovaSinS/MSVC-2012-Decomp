// Default primitive type emission from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

extern char g_10022030[];
extern char g_100176cc[];

// @ 0x1022f710 exact
void DPCCodeEmitter::GenDefaultPrimType()
{
    text.Append(g_10022030);
    text.Append(g_100176cc);
}
