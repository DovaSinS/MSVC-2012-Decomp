// Return-instruction lowering in lowerw.obj.
class Tuple;
class TupleType { public: unsigned bits; };
extern __declspec(thread) char tls_8[0x13000];
void __fastcall InsertBefore(Tuple *, Tuple *);
Tuple *__fastcall sub_101813a0(const TupleType op, void (__fastcall *cb)(Tuple *, Tuple *),
                               const TupleType type, Tuple *a, Tuple *b);

// @ 0x10181960 open frame: the original keeps ECX in ESI across the call and passes three stack arguments through a scratch slot; the build folds the frame
void __fastcall sub_10181960(const TupleType ty, Tuple *p)
{
    sub_101813a0(ty, InsertBefore, *(const TupleType *)&tls_8[0x12430], p, 0);
}
