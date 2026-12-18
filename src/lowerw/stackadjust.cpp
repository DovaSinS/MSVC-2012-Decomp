// Stack-adjust instruction lowering in lowerw.obj.
struct Tuple;
struct TupleType { unsigned bits; };
struct Tls8 { char pad[0x12430]; TupleType value; };

extern __declspec(thread) Tls8 tls_8;
extern void *g_103f99c4;
void __fastcall InsertBefore(Tuple *, Tuple *);

struct Tuple {
    static Tuple *__fastcall MakeInstr(unsigned long op, void (__fastcall *cb)(Tuple *, Tuple *),
                                       const TupleType type, Tuple *tail);
};

// @ 0x10183070 open frame: the original homes ECX with push/pop, splits the TLS offset into add eax,8 plus a displacement, and pushes the second stack argument through a scratch slot; the build folds all three
void __fastcall WvmMakeStackAdjust(int x)
{
    Tuple::MakeInstr(0x6c1, InsertBefore, *(const TupleType *)&g_103f99c4, *(Tuple **)&tls_8.value);
    (void)x;
}
