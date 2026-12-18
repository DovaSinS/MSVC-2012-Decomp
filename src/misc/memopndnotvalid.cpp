struct Register {
    char field_0[0xc];
    Register *base;
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[0x1b];
    Register *reg;
    int field_2c;
    Tuple *baseReg;
    Tuple *indexReg;
};
int ItfPartialInterf(Tuple *a, Tuple *b);

// 1 when writing one operand changes the other: a register it is addressed with, or overlapping memory.
// @ 0x101413f0 forced 0,2,3,4,5,7,9,10,8,6,1
int MemOpndNotValid(Tuple *operand, Tuple *written)
{
    if (written->kind != 1)
        return ItfPartialInterf(written, operand);
    if (operand->kind == 6) {
        Register *base = written->reg->base;
        Tuple *leaf = operand->baseReg;
        if (leaf && leaf->kind == 1 && leaf->reg->base == base)
            return 1;
        leaf = operand->indexReg;
        if (leaf && leaf->reg->base == base)
            return 1;
    }
    return 0;
}
