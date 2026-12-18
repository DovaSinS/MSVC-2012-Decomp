// Instruction construction with an "insert before" callback, lowerw.obj.
class Tuple;
class TupleType { public: unsigned bits; };
extern __declspec(thread) char tls_8[0x13000];
void __fastcall InsertBefore(Tuple *, Tuple *);
Tuple *__fastcall sub_1004d7a0(const TupleType op, void (__fastcall *cb)(Tuple *, Tuple *),
                               const TupleType type, Tuple *tail);

// @ 0x10183350 open frame: the original homes ECX with push/pop, splits the TLS offset into add eax,8 plus a displacement, and pushes the second stack argument through a scratch slot; the build folds all three
Tuple *__fastcall sub_10183350(const TupleType ty, Tuple *p)
{
    return sub_1004d7a0(ty, InsertBefore, *(const TupleType *)&tls_8[0x12430], p);
}
