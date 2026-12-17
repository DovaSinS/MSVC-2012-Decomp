// Memory resource store helpers from p2dpc.obj.
#include "p2dpc.h"

extern char g_1002853c[];
extern char g_1003afdc[];

// @ 0x102314f0 exact
void DPCCodeEmitter::GenMemResourceStoreComplete()
{
    text.Append(g_1002853c);
    text.Append(g_1003afdc);
}
