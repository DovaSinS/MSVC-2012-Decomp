// Remembering the source line of the instruction being allocated, in the global-register pass.
#include "tuple.h"

struct tagFUNC {
    char pad_0[0x48];
    int line_base;                              // 0x48: added to a line number to give the number reported
};

extern __declspec(thread) int tls_dcbc;         // the line of the current instruction
extern __declspec(thread) int tls_dcb0;         // that line plus the function's base

// @ 0x1016be40 forced 0,1,3,9,10,11,2,4,5,6,7,8
void __fastcall GrgSetLineNum(Tuple *t, tagFUNC *func)
{
    Tuple *p = t;
    while (p && p->line == 0)
        p = p->prev;
    if (!p) {
        p = t;
        while (p && p->line == 0)
            p = p->prev;
        if (!p) {
            p = t;
            p->line = 0;
        }
    }
    tls_dcbc = p->line;
    if (p->line)
        tls_dcb0 = p->line + func->line_base;
}
