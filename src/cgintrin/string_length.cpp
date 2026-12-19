#include "memory_args.h"

extern __declspec(thread) int tls_1073c;
Tuple *CgiStringLengthMain(Tuple *, Tuple *[], int);

// @ 0x101508d0 open 81% frame: omits the spare word and saves t in esi rather than using esi for the intrinsic number
Tuple *CgiStringLength(Tuple *t, Tuple *args[], int *)
{
    if (t->dst)
        return CgiStringLengthMain(t, args, t->intrinsic != 0xa7);
    if (tls_1073c == 1 && t->next->kind == 0x14 && t->next->opcode == 0x58f)
        return t->next->next;
    return t->next;
}
