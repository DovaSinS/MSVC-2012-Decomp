// Lowering: the source and destination operands of a call.
// This file declares its own Tuple to give the static callee its public name.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
};

extern TupleType g_103fa7b8;
void __fastcall LoAddCallScratchRegs(Tuple *t);

// @ 0x100e8c80 exact
void __fastcall LoAddCallSrcDst(Tuple *t)
{
    LoAddCallScratchRegs(t);
    TupleType type = g_103fa7b8;
    Tuple *r = Tuple::MakePhysReg(5, type);
    Tuple::AppendSrc(t, r);
}
