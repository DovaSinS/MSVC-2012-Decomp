// Compiler DLL pass-exit handling.

extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long, unsigned long, unsigned long, void *);
extern "C" void ExitCleanup();
extern "C" __declspec(dllimport) void *__stdcall SetEvent(void *);
extern void *g_103e7080;

struct ThreadState {
    char pad[0x6e4];
    int flag_6e4;
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x101c0b70 open frame: C-linkage TLS access emits fs:[0] (__tls_array +0) where the original has fs:[0x2c], plus an extra load
extern "C" void __fastcall ExitPass(unsigned long code)
{
    if (tls_8.flag_6e4 == 0)
        ExitCleanup();
    SetEvent(g_103e7080);
    RaiseException(0xe06d5032, 1, 1, &code);
}
