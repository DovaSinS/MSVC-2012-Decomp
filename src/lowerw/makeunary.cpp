// Unary-operation lowering in lowerw.obj.
class Tuple;
class TupleType { public: unsigned bits; };
extern __declspec(thread) char tls_8[0x13000];
void __fastcall InsertBefore(Tuple *, Tuple *);
Tuple *__fastcall sub_10102860(const TupleType op, void (__fastcall *cb)(Tuple *, Tuple *),
                               const TupleType type, Tuple *tail);

// @ 0x100ebdf0 open frame: the original saves ECX/ESI/EDI/EBP and passes the second stack argument through a scratch slot; the build folds the frame
Tuple *__fastcall sub_100ebdf0(const TupleType ty, Tuple *p)
{
    return sub_10102860(ty, InsertBefore, *(const TupleType *)&tls_8[0x12430], p);
}
