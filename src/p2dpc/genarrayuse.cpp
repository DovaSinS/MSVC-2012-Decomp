struct tagSYM { int pad[0x50 / 4]; unsigned char field_50; };
extern __declspec(thread) int tls_dcf4;
extern char g_1003da24[];
extern char g_1003da00[];
extern char g_1001d544[];
int __fastcall sub_102348a0(tagSYM *);

struct TextBuffer {
    template <class T> void __thiscall Append(T v);
    void __cdecl Format(const char *fmt, ...);
};

struct DPCCodeEmitter {
    char pad[0x18];
    TextBuffer buf;
protected:
    static int __fastcall GetSymHLSLArraySize(tagSYM *);
    void __thiscall GenSymName(tagSYM *, int);
    void __thiscall GenArrayUse(tagSYM *, unsigned, int);
};

// @ 0x1022d340 open regalloc: original keeps this in edi and sym in esi; this build uses different registers.
void __thiscall DPCCodeEmitter::GenArrayUse(tagSYM *sym, unsigned index, int arg)
{
    if (index >= (unsigned)GetSymHLSLArraySize(sym)) {
        GenSymName(sym, arg);
        if (tls_dcf4 && !sub_102348a0(sym)) {
            const char *fmt = (sym->field_50 & 8) ? g_1003da00 : g_1003da24;
            buf.Format(fmt, index);
            return;
        }
        buf.Append<char *>(g_1001d544);
    }
}
