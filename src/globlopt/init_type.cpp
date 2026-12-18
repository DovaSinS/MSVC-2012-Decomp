// The initial type recorded when a block move is folded back into a tuple.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};
extern TupleType g_103e790c;

class Tuple {
public:
    void *vtable;         // 0x0
    Tuple *next;          // 0x4
    int opcode;           // 0x8
    unsigned char kind;   // 0xc
    char pad_d[0xf];      // 0xd
    unsigned int field_1c; // 0x1c
    char pad_20[8];       // 0x20
    int field_28;         // 0x28
    int field_2c;         // 0x2c
    Tuple *src;           // 0x30
};

// @ 0x101af820 exact
TupleType __fastcall LoptGetBlockMoveInitType(Tuple *t, unsigned char *out)
{
    TupleType result = g_103e790c;
    for (Tuple *p = t->src; p; p = p->next) {
        if (p->kind == 7) {
            result.bits = p->field_28;
            *out = (p->field_1c >> 13) & 1;
            return result;
        }
    }
    return result;
}
