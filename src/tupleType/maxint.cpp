class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    __int64 MinInt() const;
    __int64 MaxInt() const;
};
class Tuple {
public:
    static __int64 FixIval(__int64 value, TupleType type);
};

// The largest value of an integer type, as a bit pattern of its size.
// @ 0x100432f0 forced 0,1,3,2
__int64 TupleType::MaxInt() const
{
    if ((bits & 0x1f000) == 0x1000)
        return Tuple::FixIval(MinInt() - 1, *this);
    return Tuple::FixIval(-1, *this);
}
