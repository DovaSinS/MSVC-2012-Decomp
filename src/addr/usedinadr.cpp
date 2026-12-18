struct tagSYM {
    char field_0[0x44];
    int field_44;
};
class Tuple {
public:
    char field_0[8];
    int opcode;
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;
    char field_28[0xc];
    Tuple *dst;
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
};

// 1 when the only use of `t` computes a register that is part of an address.
// @ 0x101a7c10 forced 0,1,2,4,5,3
int AdrUsedInAdr(Tuple *t)
{
    Tuple *use = Tuple::FindUse(t, 0);
    if (use->opcode == 0x510 && use->dst->kind == 1 && use->dst->sym->field_44)
        return 1;
    return 0;
}
