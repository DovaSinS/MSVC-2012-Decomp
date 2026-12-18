// Opcode heuristic for branch prediction.

#include "fleet/tuple_s080.h"

extern unsigned char __fastcall BpGetCondCode(Tuple *);
extern int __fastcall IsLeafPointer(Tuple *);
extern int __fastcall BpIsIntConst(Tuple *);
extern int __fastcall BpIsNot0Result(Tuple *);
extern Tuple *__fastcall FindProperDefSymBBLimited(Tuple *, Tuple *);

// @ 0x10222e70 open other: large opcode switch with nested leaf/def walks does not match byte-exactly yet
int __fastcall BpOpcodeHeuristicHelper(Tuple *t)
{
    if (!t)
        return 0;
    if ((t->type.BaseType() & 0x1f) == 0x14)
        return BpGetCondCode(t);
    if (IsLeafPointer(t->dst))
        return 1;
    return 0;
}
