class Tuple;
extern char g_10019430[];
extern char g_10022018[];
extern char g_1003dacc[];
void *__fastcall sub_10234380(Tuple *, int);

struct TextBuffer {
    template <class T> void __thiscall Append(T v);
    void __cdecl Format(const char *fmt, ...);
    void __thiscall NewLine();
};
struct Vec { int pad[0x7c]; void __thiscall push_back(Tuple *); };

struct DPCCodeEmitter {
    char pad[0xc];
    Vec *field_14;
    TextBuffer buf;   // 0x18
protected:
    void __thiscall GenLvalue(Tuple *);
    void __thiscall GenConstBufferRead(Tuple *);
};

// @ 0x1022f130 open regalloc: original keeps this on the stack and uses edi for the buffer; this build uses different registers.
void __thiscall DPCCodeEmitter::GenConstBufferRead(Tuple *t)
{
    void *a = sub_10234380((Tuple *)*(int *)((char *)t + 0x30), 0);
    void *b = sub_10234380((Tuple *)*(int *)((char *)*(int *)((char *)t + 0x30) + 4), 0);
    GenLvalue(t);
    buf.Append<char *>(g_10019430);
    buf.Format(g_1003dacc, g_10022018, b, a);
    field_14->push_back((Tuple *)((char *)this + 0xc));
    buf.NewLine();
}
