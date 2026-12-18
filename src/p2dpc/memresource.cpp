// Memory resource store helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

extern char g_1002853c[];
extern char g_1003afdc[];

// (also written as 0x102314f0 in src/p2dpc/emit.cpp, exact there; that one counts)
void DPCCodeEmitter::GenMemResourceStoreComplete()
{
    text.Append(g_1002853c);
    text.Append(g_1003afdc);
}
