// Depth-first ordering of a function's flow graph before loop recognition.
#include "fleet/flowblocks_t192.h"

void __fastcall FgThreadDFOAndFreeDeadCode(tagFUNC *);
void __fastcall FgChangeNextToDFOEx(tagFUNC *, int);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall LgBuildLoopGraph(tagFUNC *, int);
void __fastcall PogoFgRemoveDummyFlow(tagFUNC *);

extern int PogoMasterFlag;

// @ 0x10107f20 open layout: the Pogo branch is in a cold piece at the end of the original
void __fastcall FgDFOReorderLoopRecogEx(tagFUNC *func, int flag, int mode)
{
    FgThreadDFOAndFreeDeadCode(func);
    FgChangeNextToDFOEx(func, mode);
    if (!flag)
        return;
    if (PogoMasterFlag != 2) {
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        FgFindDominatorsGraph(func->graph);
    } else {
        PogoFgRemoveDummyFlow(func);
    }
    LgBuildLoopGraph(func, -1);
}
