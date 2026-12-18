#include "tuple.h"

// @ 0x10049620 open layout: the cold flags&8 block keeps a separate return and jne/jmp pair
// The original merges the cold block's return-1 path with the main path's; ours repeats the
// return and uses je instead, leaving two bytes fewer. The conditions and call match.
int __fastcall FgSafeLocation(Tuple *t)
{
    if (!(t->flags & 8)) {
        if (t->opcode == 0x551 || Tuple::HasFallThrough(t))
            return 0;
        return 1;
    }
    if (t->opcode == 0x54e || t->opcode == 0x54c || t->opcode == 0x548)
        return 0;
    return 1;
}
