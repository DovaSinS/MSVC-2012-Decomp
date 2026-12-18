// Allocate a temporary region at an aligned address inside the temp area.
__declspec(noreturn) void __cdecl fatal(int code, ...);
extern int g_1001b3e0;

long __fastcall align_base(long base, long aligned, long alignment);

struct AllotTls {
    char gap_dd14[0xdd14];
    long temp_base;                                 // +0xdd14
    char gap_11698[0x11698 - 0xdd14 - 4];
    long default_align;                             // +0x11698
};
extern __declspec(thread) AllotTls tls_0;

// @ 0x10047e30 open layout: the zero-align branch is placed cold in the original and the aligned/base values use different registers here
long __fastcall allotemp(long size, long align)
{
    long a = align;
    if (!a)
        a = tls_0.default_align;
    long aligned = (size - 1 + a) & ~(a - 1);
    long result = align_base(tls_0.temp_base, aligned, a);
    long end = result + aligned;
    tls_0.temp_base = end;
    if (end > 0x7a120000)
        fatal(0x7e, g_1001b3e0);
    return result;
}
