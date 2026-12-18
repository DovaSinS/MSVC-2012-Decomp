// Vectoriser predicates on strides and statement forms.
class TupleType { public: unsigned short bits : 12; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    int field_24;
    int field_28;
    static int __fastcall CmpIval(Tuple *, __int64);
};

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
extern const unsigned short g_1002d4e8[];

// @ 0x10164690 open other: the original loads t->type with movzx eax,word and keeps the mask/shift/compare in 32 bits (and eax,0xfff / shl eax,3 / cmp eax,0x20); the build narrows the whole expression to 16 bits (mov ax / and ax,dx / cmp ax,4). The assert block is also in the original's cold area, inline in the build
bool __fastcall VNF_IsStrideNegative(Tuple *t)
{
    if (t->kind != 7)
        assert(g_1002d4e8, 0x4d9);
    if (((t->type.bits & 0xfff) << 3) == 0x20)
        return t->field_28 < 0;
    return Tuple::CmpIval(t, 0) < 0;
}
