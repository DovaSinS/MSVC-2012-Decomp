class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
class Tuple {
public:
    char field_0[0x24];
    tagSYM *sym;
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee, unsigned char convention,
                           void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpCall(unsigned long opcode, TupleType type, Tuple *callee, unsigned char convention,
                              void (*insert)(Tuple *, Tuple *), Tuple *where);
};

// Makes a call whose result goes into a new temporary register.
// @ 0x101ac330 exact
Tuple *Tuple::MakeTmpCall(unsigned long, TupleType type, Tuple *callee, unsigned char convention, void (*insert)(Tuple *, Tuple *),
                          Tuple *where)
{
    Tuple *tmp = MakeTmpReg(type);
    Tuple *call = MakeCall(0x545, type, tmp, callee, convention, insert, where);
    tmp->sym->def = call;
    return call;
}
