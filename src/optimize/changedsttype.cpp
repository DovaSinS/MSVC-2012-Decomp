class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    char field_0[0x18];
    int def;
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    tagSYM *reg;
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
};

// Gives a destination another type. A temporary with a single definition is its own register again.
// @ 0x10170fe0 exact
void OptChangeDstType(Tuple *dst, TupleType type)
{
    if (dst->type.bits != type.bits) {
        Tuple::ChangeLeafType(dst, type);
        if (dst->kind == 1 && dst->sym->def)
            dst->reg = dst->sym;
    }
}
