class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    int Size() const { return bits & 0xfff; }
    int Base() const { return (bits >> 12) & 0x1f; }
};
class VectorOpcodeTable {
    enum vdtypeinfo_t { VD_0 };
    static bool MatchType(TupleType type, vdtypeinfo_t info);
};

// Whether a table entry covers a type: its size in bits, and one bit each for float, signed and unsigned.
// @ 0x10174d80 forced 0,1,5,2,3,4
bool VectorOpcodeTable::MatchType(TupleType type, vdtypeinfo_t info)
{
    int wanted = type.Size() * 8;
    if (type.Base() == 5)
        wanted |= 1;
    else if (type.Base() == 1)
        wanted |= 2;
    else
        wanted |= 4;
    return (info & wanted) == wanted;
}
