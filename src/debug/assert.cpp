// The compiler's own assertion failure path.
#include <intrin.h>

// Nerrors is an InterlockedCounter<long>; the increment is interlocked.
template<class T> class InterlockedCounter {
public:
    volatile T value;
};
extern InterlockedCounter<long> Nerrors;

__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x101c01d0 exact
__declspec(noreturn) void __fastcall assert(unsigned short const *file, int line)
{
    _InterlockedIncrement(&Nerrors.value);
    fatal(1, file, line);
}
