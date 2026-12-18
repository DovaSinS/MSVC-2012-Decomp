// Recognising non-zero results.

#include "fleet/tuple_s080.h"

extern Tuple *__fastcall FindProperDefSymBBLimited(Tuple *, Tuple *);
extern int __fastcall BpIsNot0Result(Tuple *);

// @ 0x10222db0 open other: recursive switch on opcode with FindProperDefSymBBLimited does not match byte-exactly yet
int __fastcall BpIsNot0Result(Tuple *t)
{
    if (!t)
        return 0;
    if (t->kind == 0xe)
        return 1;
    return 0;
}
