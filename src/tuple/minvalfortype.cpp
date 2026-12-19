class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    static __int64 MinValForType(TupleType type);
};

// The smallest value of a type: the sign bit alone and everything above it, 0 for unsigned types.
// @ 0x1012dd50 forced 0,1,3,2
__int64 Tuple::MinValForType(TupleType type)
{
    __int64 value;
    if ((type.bits & 0x1f000) == 0x1000)
        value = (__int64)-1 << ((type.bits & 0xfff) * 8 - 1);
    else
        value = 0;
    return value;
}
