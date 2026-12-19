// build: ltcg /Ob1
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *definer;
};
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
class Tuple {
public:
    char field_0[0x24];
    tagSYM *sym;
    char field_28[0xc];
    Tuple *dst;
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *,
                                   unsigned short, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};

// LTCG needs the temporary builder and a caller using the other insertion callback.
Tuple *Tuple::MakeTmpIntrinsic(unsigned long, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                               Tuple *, unsigned short number, Insert insert, Tuple *where)
{
    Tuple *dest = MakeTmpReg(type);
    Tuple *instr = MakeIntrinsic(0x553, type, dest, a, b, c, 0, number, insert, where);
    dest->sym->definer = instr;
    return instr;
}

Tuple *Tuple::MakeTmpIntrinsic(unsigned short n, TupleType type, Tuple *a, Tuple *b, Tuple *c, Insert, Tuple *where)
{
    return MakeTmpIntrinsic(0x553, type, a, b, c, 0, n, InsertBefore, where);
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
extern TupleType g_103fa81c;

// @ 0x10252ff0 exact
Tuple *MdmGetTlsArrayBase(Tuple **where)
{
    unsigned n = GenFiber.value ? 0xb9f : 0xb9e;
    *where = Tuple::MakeTmpIntrinsic(0x553, g_103fa81c, 0, 0, 0, 0, n, Tuple::InsertListAfter, *where);
    return (*where)->dst;
}
