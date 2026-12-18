#include "fleet/p2dpc_s016.h"

extern char g_1003d9bc[];
extern char g_1003d9c4[];
extern char g_1003d9cc[];
extern char g_1003d9d4[];

// @ 0x1022d470 open schedule: the original hoists one add ecx,0x18 into the middle branch and keeps another at the merge; the build emits just one
void DPCCodeEmitter::GenBaseTypeReinterpreter(BASE_TYPE_ID_TYPE type)
{
    if (type == 0)
        text.Append(g_1003d9c4);
    else if (type == 1)
        text.Append(g_1003d9bc);
    else if ((unsigned)type <= 4)
        text.Append(g_1003d9cc);
    else
        text.Append(g_1003d9d4);
}
