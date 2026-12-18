// Whether an instruction needs a separate issue resource and so cannot share a cycle with another.
#include "tuple.h"
#include "symtab.h"

extern int tls_index;
extern __declspec(thread) int tls_11450;

// @ 0x100e59d0 open schedule: the original keeps a redundant `cmp opcode,0x216` and a second return-one block for it; this compiler folds the two into one shared return. Everything before that point matches byte for byte.
int __fastcall SchmdTupRequiresSeparaterResource(Tuple *t)
{
    if ((tls_850->flags_398 & 0x40) || tls_11450)
        return 1;
    unsigned opcode = t->opcode;
    if (opcode == 0x11 || opcode == 0x200 || opcode == 0x203)
        return 1;
    if (opcode <= 0x214)
        return 0;
    if (opcode <= 0x216)
        return 1;
    return 1;
}
