// UseArray and UseDwordType of the DPC code emitter.
#include "fleet/tuple_s015.h"

struct tagSYM {
    unsigned int field_0;
    char pad[8];
    void *field_c;
};

class DPCCodeEmitter {
protected:
    static int __fastcall UseArray(tagSYM *sym);
    static int __fastcall UseDwordType(Tuple *t);
    static int __fastcall UseDwordType(TupleType type);
};

// (also written as 0x10237920 in src/p2dpc/tupletype.cpp, exact there; that one counts) other: the original passes the type through a stack slot, this compiler pushes it directly
int __fastcall DPCCodeEmitter::UseDwordType(Tuple *t)
{
    return UseDwordType(*(TupleType *)((char *)t + 0x10));
}

// @ 0x102372d0 open other: the original passes the type through a stack slot and returns via a register, this build pushes directly
int __fastcall DPCCodeEmitter::UseArray(tagSYM *sym)
{
    Tuple *t = (Tuple *)sym->field_c;
    if (t->type.bits == 0) {
        if (!UseDwordType(*(TupleType *)&sym->field_0))
            return 1;
    }
    return 0;
}
