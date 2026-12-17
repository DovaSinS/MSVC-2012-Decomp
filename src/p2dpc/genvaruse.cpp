class Tuple;
extern char g_1002bb2c[];
extern char g_1002853c[];

struct TextBuffer {
    template <class T> void __thiscall Append(T v);
};

struct DPCCodeEmitter {
    char pad[0x18];
    TextBuffer buf;
protected:
    void __thiscall GenVar(Tuple *, int, int, int, int);
    int __thiscall GenSrcOprReinterpreter(Tuple *);
    void __thiscall GenVarUse(Tuple *, int, int, int);
};

// @ 0x102337f0 open regalloc: original keeps a flag in ebx and this in esi; this build uses different registers.
void __thiscall DPCCodeEmitter::GenVarUse(Tuple *t, int a, int b, int c)
{
    bool flag = false;
    if (b == 0 && a != 0 && *(unsigned char *)((char *)t + 0xc) != 3) {
        if (GenSrcOprReinterpreter(t)) {
            buf.Append<char *>(g_1002bb2c);
            flag = true;
        }
    }
    if (!flag)
        GenVar(t, 0, b, c, 0);
    if (flag)
        buf.Append<char *>(g_1002853c);
}
