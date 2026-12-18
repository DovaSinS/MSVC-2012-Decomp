// Loop recognition.
#include "flowblocks.h"

struct tagSYMBOL;
enum LG_OPTIONS { LG_NONE = 0 };

void FgThreadDFOAndFreeDeadCode(tagFUNC *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void LgBuildLoopGraph(tagFUNC *, LG_OPTIONS);
void FgRemoveDuplicateArcs(tagFUNC *);

// @ 0x10081e10 open frame: every instruction matches except the original's dead push ecx / pop ecx and the build tail-jumps to FgRemoveDuplicateArcs
void __fastcall FgLoopRecog(tagFUNC *func, int flags)
{
    FgThreadDFOAndFreeDeadCode(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgFindDominatorsGraph(func->graph);
    LgBuildLoopGraph(func, LG_NONE);
    if (flags)
        FgRemoveDuplicateArcs(func);
}
