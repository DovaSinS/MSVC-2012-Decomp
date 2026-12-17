extern char g_1003d9a4[];
extern char g_1003d9a0[];
extern char g_1003d9b4[];
extern char g_1003d9ac[];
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
    void __thiscall GenPrimType(TupleType);
};

// @ 0x10232350 open schedule: original uses a jump table with sub-immediate comparisons; this build uses a different branch order.
void __thiscall DPCCodeEmitter::GenPrimType(TupleType t)
{
    unsigned v = t.value;
    const char *s;
    switch (v) {
    case 0x3008: case 0x1000: case 0x2200: case 0x2204: case 0x3000: case 0x3004:
        s = g_1003d9a0; break;
    case 0x1001: case 0x1004: case 0x1005: case 0x1009: case 0x2004: case 0x2008: case 0x2009: case 0x3009:
        s = g_1003d9b4; break;
    case 0x2208: case 0x200c:
        s = g_1003d9ac; break;
    default:
        assert(g_1001b140, 0x1431);
        s = g_1003d9a0; break;
    }
    buf.Append<char *>((char *)s);
}
