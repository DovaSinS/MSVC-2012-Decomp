#include "fleet/p2dpc_s016.h"

extern char g_10019430[];
extern char g_1002bb2c[];

// @ 0x1022d3e0 open regalloc: the original saves `this` with push ecx / pop ecx around the body; the build keeps it in esi and edi only
int DPCCodeEmitter::GenAssignmentOperator(Tuple *t)
{
    text.Append(g_10019430);
    int r = GenDstOprReinterpreter(t);
    if (r)
        text.Append(g_1002bb2c);
    return r;
}
