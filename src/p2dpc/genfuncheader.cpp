extern char g_10022058[];
extern char g_10022040[];
extern char g_10022088[];
extern char g_10022078[];
extern char g_1003dfbc[];
extern char g_1003da08[];
class Tuple;
struct TextBuffer {
    template <class T> void __thiscall Append(T v);
    void __cdecl Format(const char *fmt, ...);
    void __thiscall NewLine();
};
struct Vec { int pad[0x7c]; void __thiscall push_back(Tuple *); };

struct HLSLEmitter {
    char pad[0xc];
    Vec *field_14;
    TextBuffer buf;   // 0x18
    virtual void __thiscall GenFuncHeader();
private:
    void __thiscall GenDisabledRules();
    void __thiscall GenMathIncludes();
    void __thiscall GenBufferMemOpMacros();
    void __thiscall GenBufferDecl();
    void __thiscall GenGroupVarsDecl();
    void __thiscall GenConstBufferAndThreadGroupDecl();
};

// @ 0x10230250 open schedule: original tails with a jmp to NewLine and keeps this in ebx; this build uses a call.
void __thiscall HLSLEmitter::GenFuncHeader()
{
    GenDisabledRules();
    GenMathIncludes();
    GenBufferMemOpMacros();
    GenBufferDecl();
    GenGroupVarsDecl();
    GenConstBufferAndThreadGroupDecl();
    buf.Format(g_1003dfbc, g_10022078, g_10022088, g_10022040, g_10022058);
    Vec *v = (Vec *)*(int *)((char *)field_14 + 0x7c);
    v->push_back((Tuple *)((char *)this + 0xc));
    buf.NewLine();
    buf.Append<char *>(g_1003da08);
    v->push_back((Tuple *)((char *)this + 0xc));
    buf.NewLine();
}
