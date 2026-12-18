// Numbering the blocks of a flow graph.
#include "flowblocks.h"

struct tagSYMBOL;

extern __declspec(thread) int tls_dc50;
__declspec(noreturn) void __cdecl fatal(int code, ...);
void __cdecl warning(int flags, unsigned code, ...);
unsigned short *__fastcall SSGetUnameW(tagSYMBOL *);

// @ 0x1010b900 open layout: the instructions match but the build inverts the overflow branch and keeps the error path inline while the original moves it to the cold area
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *sym, int verbose)
{
    int count = 0;
    for (tagBLOCK *b = graph->first; b; b = b->next)
        b->number = count++;
    if (count >= 0x7fffffff) {
        if (verbose)
            fatal(0x35, SSGetUnameW(sym));
        warning(4, 0x2d9);
        return 0;
    }
    tls_dc50 = count;
    return 1;
}
