class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char storage;
};
class Tuple {
public:
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeSymSimple(tagSYM *sym);
};
extern const unsigned long SymExtractOpcode[];

// A symbol operand with the opcode its storage class asks for and its own type.
// @ 0x1016c050 exact
Tuple *Tuple::MakeSymSimple(tagSYM *sym)
{
    return MakeSym(SymExtractOpcode[sym->storage], sym->type, sym);
}
