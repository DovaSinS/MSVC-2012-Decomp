class Tuple {
public:
    int field_0, field_4, field_8;
    unsigned char type;
    int field_10;
    Tuple *next;
};
extern char g_1002bb2c[];
extern char g_10028538[];
extern char g_1003dc98[];
extern char g_1002853c[];
struct TextBuffer {
    template <class T> void __thiscall Append(T v);
    void __cdecl Format(const char *fmt, ...);
};
struct DPCCodeEmitter {
    char pad[0x18];
    TextBuffer buf;
protected:
    void __thiscall GenVarUse(Tuple *, int, int, int);
    void __thiscall GenIntrinArgs(Tuple *, int);
};

// @ 0x10230c40 open regalloc: original keeps this on the stack and uses edi for the buffer; this build uses different registers.
void __thiscall DPCCodeEmitter::GenIntrinArgs(Tuple *t, int arg)
{
    buf.Append<char *>(g_1002bb2c);
    int first = 0;
    for (Tuple *p = (Tuple *)*((int *)t + 0x30 / 4); p; p = p->next) {
        if (first)
            buf.Append<char *>(g_10028538);
        if (p->type != 0xb && (((1u << p->type) & 6) != 0) && p->field_10 == 0x5008) {
            buf.Format(g_1003dc98, arg);
        } else {
            GenVarUse(p, 1, 0, 0);
        }
        first = 1;
    }
    buf.Append<char *>(g_1002853c);
}
