// Exit after an unrecoverable error.
#include <intrin.h>

template<class T> class InterlockedCounter {
public:
    volatile T value;
};
extern InterlockedCounter<long> Nerrors;

extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl exit(int);

// @ 0x101d4550 open frame: the original does `push ecx` to save the unused fastcall argument; the build omits it
__declspec(noreturn) void __fastcall ExitP2(int code)
{
    exit(_InterlockedIncrement(&Nerrors.value));
}
