// TupleType helpers from p2dpc.obj.
#include "fleet/p2dpc_s018.h"

// TupleType is a class with non-trivial copy, which is why passing it by value uses the
// push/mov [esp]/call sequence rather than a direct push.
class TupleType {
public:
    int value;
    TupleType() : value(0) {}
    TupleType(const TupleType &o) : value(o.value) {}
};

class Tuple {
public:
    char field_0[0x10];
    TupleType field_10;
};

// @ 0x10237920 exact
int __fastcall DPCCodeEmitter::UseDwordType(Tuple *t)
{
    TupleType tt = t->field_10;
    return UseDwordType(tt);
}

int __fastcall DPCCodeEmitter::UseDwordType(TupleType tt) { return tt.value; }
