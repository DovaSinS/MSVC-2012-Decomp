// Branch instruction lowering in lowerw.obj.
class Tuple;
class TupleType { public: unsigned bits; unsigned BaseType() const { return (bits >> 12) & 0x1f; } };
struct TupleRef { Tuple *p; };
extern __declspec(thread) char tls_12438[0x100];
void __fastcall InsertBefore(Tuple *, Tuple *);

class Tuple {
public:
    static Tuple *__fastcall MakeBranch(unsigned char a, Tuple *b, Tuple *c, Tuple *d,
                                        Tuple *e, void (__fastcall *f)(Tuple *, Tuple *), Tuple *g);
};

// @ 0x100eb0d0 open frame: the original reserves a slot with push ecx, holds the TLS index in ESI, and passes the tail pointer straight from [ebp+0xc]; the build homes the argument differently and uses EDX for the TLS index
Tuple *__fastcall sub_100eb0d0(const TupleType ty, unsigned char flag, TupleRef t)
{
    Tuple *r = Tuple::MakeBranch(flag, t.p, t.p, 0, 0, InsertBefore, *(Tuple **)tls_12438);
    *(unsigned short *)((char *)r + 0x44) = *(const unsigned short *)&ty;
    return r;
}
