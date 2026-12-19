// Replace a comparison's operands with constants so that it is always true or false.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *oldSrc, Tuple *newSrc);
};

extern TupleType g_103f9880;

// @ 0x101ed3a0 exact
void __fastcall WpaMakeCmpTautology(Tuple *t, unsigned char which)
{
    Tuple *one = Tuple::MakeIntConst(g_103f9880, 1);
    Tuple *zero = Tuple::MakeIntConst(g_103f9880, 0);
    if (which == 1) {
        Tuple::ReplaceSrc(t, t->src, one);
        Tuple::ReplaceSrc(t, t->src->next, one);
    } else if (which == 2 || which == 4 || which == 6) {
        Tuple::ReplaceSrc(t, t->src, one);
        Tuple::ReplaceSrc(t, t->src->next, zero);
    } else {
        Tuple::ReplaceSrc(t, t->src, zero);
        Tuple::ReplaceSrc(t, t->src->next, one);
    }
}
