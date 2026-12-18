// Compiler DLL entry points and message/output helpers.

extern "C" void __fastcall ExitPass(unsigned long);

// @ 0x101c0bf0 exact
extern "C" void __stdcall AbortCompileAPC(void *)
{
    ExitPass(0x80);
}

extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long, unsigned long, unsigned long, void *);

// @ 0x101c0b50 exact
void HardTerminate()
{
    unsigned long code = 0x81;
    RaiseException(0xe06d5032, 1, 1, &code);
}

extern "C" __declspec(dllimport) void *__stdcall __iob_func();
extern "C" __declspec(dllimport) unsigned long __cdecl fwrite(const void *, unsigned long, unsigned long, void *);

// @ 0x101c0bc0 open regalloc: the original keeps msg+1 in ecx (lea ecx,[esi+1]); the build uses ebx and an extra push ebx
extern "C" void __fastcall WriteMessage(const char *msg)
{
    const char *start = msg + 1;
    const char *p = msg;
    do {} while (*p++);
    unsigned long len = p - start;
    fwrite(msg, 1, len, (char *)__iob_func() + 0x40);
}
