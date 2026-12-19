// build: ltcg /EHs-c- /Ob1
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T, class Alloc> class vector {
    T *first, *last, *limit;
protected:
    void _Tidy();
public:
    vector(unsigned, const T &);
    ~vector() { _Tidy(); }
    T &operator[](int i) { return first[i]; }
};
}
enum TyBaseType { VectorType = 12 };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    unsigned bits;
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    TupleType(TyBaseType type, unsigned short size) { Init(type, size, DefaultAlign); }
    TupleType(TyBaseType, unsigned short, TyFEAlign);
    TupleType(const TupleType &other) : bits(other.bits) {}
};
// Keep a general caller visible so LTCG cannot specialize Init to VectorType.
TupleType::TupleType(TyBaseType type, unsigned short size, TyFEAlign align)
{
    Init(type, size, align);
}
struct tagSYMBOL;
// Init ignores the alignment parameter in this specialization.
void TupleType::Init(TyBaseType type, unsigned short size, TyFEAlign)
{
    bits = ((type & 31) << 12) | (size & 0xfff);
}
tagSYMBOL *MscMakeVectorFeSym(unsigned char *, TupleType);

// @ 0x1014eb10 exact
tagSYMBOL *MscCreateSpecialSSEConstant(char *const, int size, int stride,
                                      unsigned char fill, unsigned char high)
{
    std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > data(size, fill);
    for (int i = 0; i < size; i += stride)
        data[i + stride - 1] = high;
    return MscMakeVectorFeSym(&data[0], TupleType(VectorType, size));
}
