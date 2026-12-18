#include "p2dpc.h"

extern "C" {
    __declspec(dllimport) void *__stdcall LoadLibraryW(const unsigned short *);
    __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
}
__declspec(noreturn) void __cdecl fatal(int, ...);

extern const unsigned short *g_10022190;
extern const char *g_1001d688;
extern const unsigned short *g_10022178;
extern const char *g_1001d67c;
extern const unsigned short *g_10022160;

struct D3DCompilerHandle {
    void *hModule;
    void *p1;
    void *p2;
};

template <int N, class T> T *__fastcall Allocate();

struct InitD3DCompilerHandle {
    static D3DCompilerHandle *__fastcall create_new_value();
};

// @ 0x1023af70 open regalloc: original caches the library name in ebx and reuses eax for GetProcAddress; this build reloads globals and uses different registers.
D3DCompilerHandle *__fastcall InitD3DCompilerHandle::create_new_value()
{
    D3DCompilerHandle *h = Allocate<5, D3DCompilerHandle>();
    const unsigned short *libName = g_10022190;
    h->hModule = LoadLibraryW(libName);
    if (!h->hModule)
        fatal(0x6c, libName);
    h->p1 = GetProcAddress(h->hModule, g_1001d688);
    if (!h->p1)
        fatal(0x6d, g_10022178, libName);
    h->p2 = GetProcAddress(h->hModule, g_1001d67c);
    if (!h->p2)
        fatal(0x6d, g_10022160, libName);
    return h;
}
