// Building the initial, empty flow graph of a function.
#include "fleet/flowblocks_t192.h"

struct tagFLOWGRAPH;
tagFLOWGRAPH *__fastcall FgInitialize(int);
tagBLOCK *__fastcall FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);

extern __declspec(thread) int tls_dc48;
extern __declspec(thread) int tls_dc50;

// @ 0x101ae390 open frame: the original has an unused push ecx slot; the build omits it
void __fastcall FgBuildNullFlowGraph(tagFUNC *func, Tuple *a, Tuple *b, int n)
{
    tls_dc50 = 0;
    tls_dc48 = 0;
    func->graph = FgInitialize(n);
    FgInsertBlock(func, 0, a, b);
}
