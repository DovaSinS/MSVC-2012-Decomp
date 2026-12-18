class Tuple;
extern char g_1003afdc[];
extern char g_1003dabc[];
extern char g_10028538[];
extern char g_1003dac8[];

struct TextBuffer {
    template <class T> void __thiscall Append(T v);
};

struct DPCCodeEmitter {
    char pad[0x18];
    TextBuffer buf;
protected:
    void __thiscall GenVarUse(Tuple *, int, int, int);
    void __thiscall GenDoubleUse(Tuple *, int);
    void __thiscall GenDoubleAssignRhs(Tuple *);
};

// @ 0x1022f890 open schedule: original shares the Append call site and keeps this in edi; this build emits separate calls.
void __thiscall DPCCodeEmitter::GenDoubleAssignRhs(Tuple *t)
{
    if (*(unsigned char *)((char *)t + 0xc) == 8) {
        GenVarUse(t, 1, 0, 0);
        buf.Append<char *>(g_1003afdc);
        return;
    }
    buf.Append<char *>(g_1003dabc);
    GenDoubleUse(t, 1);
    buf.Append<char *>(g_10028538);
    GenDoubleUse(t, 0);
    buf.Append<char *>(g_1003dac8);
}
