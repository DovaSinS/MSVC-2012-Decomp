class Tuple;
extern char g_1001d5f4[];
extern char g_10021ff8[];
extern char g_1002bb2c[];
extern char g_1001b198[];
extern char g_10028578[];
extern char g_1002853c[];
struct TextBuffer {
    template <class T> void __thiscall Append(T v);
};
struct DPCCodeEmitter {
    char pad[0xe0];
    char *tmpBuffer;
    char pad2[0x10];
    int field_f0;
    TextBuffer buf;
protected:
    void __thiscall GenOffset(Tuple *, int);
    void __thiscall GenMemResourceLoad(Tuple *, unsigned, int);
};

// @ 0x10231380 open regalloc: original keeps this in edi and tuple in ebx; this build uses different registers.
void __thiscall DPCCodeEmitter::GenMemResourceLoad(Tuple *t, unsigned a, int b)
{
    if (!t)
        return;
    buf.Append<char *>(field_f0 ? g_1001d5f4 : g_10021ff8);
    buf.Append<char *>(g_1002bb2c);
    buf.Append<char *>(tmpBuffer);
    if (b)
        buf.Append<char *>(g_1001b198);
    if (t)
        buf.Append<char *>(g_10028578);
    GenOffset(t, a);
    buf.Append<char *>(g_1002853c);
}
