// Removing symbol-set tuples from a lowered instruction's operand lists.
class TupleType { public: unsigned bits; };
class tagBLOCK;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line, field_22;
    int field_24, field_28, field_2c;
    Tuple *src, *dst;
    static Tuple * __fastcall UnlinkSrc(Tuple *t, Tuple *p);
    static Tuple * __fastcall UnlinkDst(Tuple *t, Tuple *p);
};

// @ 0x101a5410 forced 0,1,3,4,5,7,8,2,6
void __fastcall WvmLoRemoveSymSets(Tuple *t)
{
    Tuple *p = t->src;
    while (p) {
        Tuple *next = p->next;
        if (p->kind == 0x0b)
            Tuple::UnlinkSrc(t, p);
        p = next;
    }
    for (Tuple *q = t->dst; q; ) {
        Tuple *next = q->next;
        if (q->kind == 0x0b)
            Tuple::UnlinkDst(t, q);
        q = next;
    }
}
