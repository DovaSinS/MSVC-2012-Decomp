// Building the flow graph of a function from its tuple list.
#include "fleet/flowblocks_t192.h"

void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgDeleteUnusedLabels(tagFUNC *);
void __fastcall FgBuildBasicBlocks(tagFUNC *);
void __fastcall FgAddAllArcs(tagFUNC *);
void __fastcall FgSortFlow(tagFUNC *);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);

extern __declspec(thread) int tls_dc4c;
extern __declspec(thread) int tls_1073c;

// @ 0x10108b80 open frame: the original has an unused push ecx slot; the build omits it
void __fastcall FgBuildFlowGraph(tagFUNC *func, int)
{
    FgFreeExistingGraph(func);
    tls_dc4c = 0;
    FgCoalesceLabels(func);
    FgDeleteUnusedLabels(func);
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
    FgSortFlow(func);
    if (tls_1073c == 2)
        PogoFgAnnotateFlowGraph(func);
}
