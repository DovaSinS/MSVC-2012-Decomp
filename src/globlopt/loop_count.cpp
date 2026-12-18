// Conversion of a loop count into a tuple.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};
class Tuple {
public:
    char pad_0[0x18];
    Tuple *field_18;
};
struct tagLOOP;
struct tagFUNC;
Tuple *__fastcall LoptMakeLoopCountTemp(tagLOOP *loop, tagFUNC *fn);
Tuple *__fastcall RdrAddCvts(Tuple **a, TupleType b, Tuple **c);
extern __declspec(thread) Tuple *tls_ddf8;
extern __declspec(thread) Tuple *tls_de54;

// @ 0x10157670 exact
Tuple *__fastcall LoptConvertLoopCount(tagLOOP *loop, TupleType type, tagFUNC *fn)
{
    LoptMakeLoopCountTemp(loop, fn);
    Tuple *slots[3];
    slots[2] = tls_ddf8;
    slots[1] = tls_de54->field_18;
    RdrAddCvts(&slots[2], type, &slots[1]);
    return slots[2];
}
