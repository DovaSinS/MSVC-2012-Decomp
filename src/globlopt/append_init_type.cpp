// Appending a block-move initialisation constant to a tuple.

class TupleType { public: unsigned bits; TupleType() : bits(0) {} TupleType(const TupleType &o) : bits(o.bits) {} };
extern TupleType g_103e7908;
class Tuple {
public:
    char pad_0[0x1c];
    unsigned field_1c;
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
};

// @ 0x10157dd0 exact
void __fastcall LoptAppendBlockMoveInitType(Tuple *t, TupleType type, unsigned char flag)
{
    Tuple *c = Tuple::MakeIntConst(g_103e7908, type.bits);
    Tuple::AppendSrc(t, c);
    unsigned f = (unsigned)flag << 13;
    c->field_1c ^= (f ^ c->field_1c) & 0x2000;
}
