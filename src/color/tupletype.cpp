// TupleType's copy constructor, in the tupleType.obj group.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other);
};

// @ 0x101b6a40 exact
TupleType::TupleType(const TupleType &other) : bits(other.bits) {}
