// Exit after an unrecoverable error.
#include <intrin.h>

template<class T> class InterlockedCounter {
public:
    volatile T value;
};
extern InterlockedCounter<long> Nerrors;

extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl exit(int);

// @ 0x101d4550 forced frame align pad
__declspec(noreturn) void __fastcall ExitP2(int code)
{
    exit(_InterlockedIncrement(&Nerrors.value));
}
