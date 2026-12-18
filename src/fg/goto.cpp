// Making goto branches.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    struct { unsigned bits; } type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;

    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
};

extern __declspec(thread) int tls_123f4;
void __fastcall InsertBefore(Tuple *, Tuple *);

// @ 0x10048440 open frame: every instruction matches except the original's dead push ecx / pop ecx pair around the call
Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b)
{
    unsigned long opcode = 0x103 + (tls_123f4 ? 0x444 : 0);
    return Tuple::MakeBranch(opcode, 0, a, nullptr, nullptr, InsertBefore, b);
}
