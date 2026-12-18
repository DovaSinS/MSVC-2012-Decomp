// condopt.obj: TupleType methods.

class TupleType {
public:
    unsigned bits;
    operator const unsigned long() const;
};

// @ 0x101bd190 exact
TupleType::operator const unsigned long() const
{
    return bits;
}
