// build: ltcg
// globdf.obj: initialising a function's data-flow graph.
#include "globdf.h"

void __fastcall GdfInitFlowGraphNode(tagBLOCK *block, int phase);

// @ 0x1009cb50 open other: the original saves the incoming ecx with push/pop ecx; ours keeps the list in esi instead; all other instructions match
void GdfInitFlowGraph(tagFUNC *func, int phase)
{
    freemem(MEMPOOL_GLOBAL);
    GdfFlowNode *node = (GdfFlowNode *)func->field_8;
    for (; node; node = node->next)
        GdfInitFlowGraphNode((tagBLOCK *)node, phase);
}
