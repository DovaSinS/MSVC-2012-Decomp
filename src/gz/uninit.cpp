// gz.obj: record an uninitialised definition for the runtime check.

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

struct tagSYM {};

extern const TupleType g_103e79c4;
extern __declspec(thread) Tuple *tls_e0b8[];
void __fastcall InsertBefore(Tuple *, Tuple *);

// @ 0x101c99e0 open regalloc: the original pushes InsertBefore before MakeIntConst and keeps ecx for the second call's hidden return slot; the build pushes ecx first and needs an extra ebx. Same calls otherwise.
void __fastcall RtcUninitDef(Tuple *t, int idx, tagSYM *sym)
{
    Tuple *c = Tuple::MakeIntConst(g_103e79c4, 1);
    Tuple *src = tls_e0b8[idx];
    Tuple::MakeUnary(0x510, g_103e79c4, src, c, InsertBefore, t);
    (void)sym;
}
