// Decides whether a call site may be inlined given its Pogo data.
#include "pogo_types.h"

// @ 0x102015f0 open other: not yet reconstructed byte-exact; the decision tree still differs
int __fastcall PogoAllowInline(tagFUNC *func, Tuple *call, int *a, int *b)
{
    (void)func; (void)call; (void)a; (void)b;
    return 0;
}
