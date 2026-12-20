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

extern "C" __declspec(dllimport) void *__cdecl __iob_func();
extern "C" __declspec(dllimport) unsigned long __cdecl fwrite(const void *, unsigned long, unsigned long, void *);
extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)

// @ 0x101c0bc0 exact
extern "C" void __fastcall WriteMessage(const char *msg)
{
    fwrite(msg, strlen(msg), 1, (char *)__iob_func() + 0x40);   // one record of the message's length, to stderr
}
