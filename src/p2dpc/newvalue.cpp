#include "fleet/p2dpc_s016.h"

// getmem(unsigned pool, unsigned size) is declared in pool.h
extern "C++" __declspec(noreturn) void __cdecl fatal(int code, ...); // ?fatal@@YAXHZZ
extern char g_1001d65c[];
extern char g_1001d658[];
extern char g_1001d670[];

extern "C" __declspec(dllimport) void *__stdcall LoadLibraryW(const wchar_t *name);
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *lib, const char *name);

struct DpcmiHandle {
    void *library;                              // 0
    void *proc;                                 // 4
};

struct InitDpcmiHandle {
    static DpcmiHandle *__fastcall create_new_value();
};

// @ 0x1023afe0 open layout: fatal calls placed in a cold block at the end; the original keeps them inline
DpcmiHandle *InitDpcmiHandle::create_new_value()
{
    DpcmiHandle *h = (DpcmiHandle *)getmem(5, 8); // pool 5, 8 bytes
    h->library = LoadLibraryW((const wchar_t *)g_1001d65c);
    if (!h->library)
        fatal(0x6c, g_1001d65c);
    h->proc = GetProcAddress(h->library, g_1001d658);
    if (!h->proc)
        fatal(0x6d, g_1001d670, g_1001d65c);
    return h;
}
