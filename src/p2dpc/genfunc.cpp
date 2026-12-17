class Tuple;
struct TextBuffer {
    template <class T> void __thiscall Append(T v);
    void __thiscall NewLine();
};
extern char g_1002d548[];
bool __fastcall IsDPDebugInfoGenerationEnabled();
void __fastcall EndTuple(unsigned, unsigned, unsigned short);

struct Vec {
    int pad[0x7c];
    void __thiscall push_back(Tuple *);
};

struct DPCCodeEmitter {
    char pad0[8];
    void *field_8;
    Vec *field_14;
    TextBuffer buf;   // 0x18
    char pad2[0xb0];
    int field_f8;
    void *field_fc;
    unsigned short field_d4;
    unsigned field_cc;
public:
    void __thiscall GenFunc();
protected:
    void __thiscall GenDecls();
    void __thiscall GenBlock(void *);
    void __thiscall GenSideEffects();
};

// @ 0x102301d0 open regalloc: original keeps this in edi and uses several stack saves; this build uses different registers.
void __thiscall DPCCodeEmitter::GenFunc()
{
    GenDecls();
    void *func = *(void **)*(void **)((char *)field_8 + 8);
    GenBlock(*(void **)func);
    if (field_f8) {
        GenSideEffects();
        buf.Append<char *>(g_1002d548);
        field_14->push_back((Tuple *)((char *)this + 0xc));
        buf.NewLine();
    }
    if (IsDPDebugInfoGenerationEnabled()) {
        EndTuple(*(unsigned *)field_fc, field_cc, field_d4);
    }
}
