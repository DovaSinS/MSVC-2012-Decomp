extern char g_1003d9c4[];
extern char g_1003d9bc[];
extern char g_1003d9d4[];
extern char g_1003d9cc[];
extern const char g_1001b140[];
extern "C" void __cdecl assert(const char *, ...);

struct TextBuffer {
    template <class T> void __thiscall Append(T v);
};
class TupleType { public: unsigned value; };
struct DPCCodeEmitter {
    char pad[0x18];
    TextBuffer buf;
protected:
    void __thiscall GenReinterpreter(TupleType);
};

// @ 0x102326d0 open schedule: original uses a chain of subtract-and-compare with three shared Append targets; this build emits a jump table.
void __thiscall DPCCodeEmitter::GenReinterpreter(TupleType t)
{
    unsigned v = t.value;
    const char *s;
    switch (v) {
    case 0x1001: case 0x1004: case 0x1008: case 0x9000:
        s = g_1003d9d4; break;
    case 0x2001: case 0x2004: case 0x2008: case 0x3008: case 0x6001: case 0x6004:
        s = g_1003d9cc; break;
    case 0x5004: case 0x5008:
        s = g_1003d9c4; break;
    case 0x3004:
        s = g_1003d9bc; break;
    default:
        assert(g_1001b140, 0x14a3);
        s = g_1003d9bc; break;
    }
    buf.Append<char *>((char *)s);
}
