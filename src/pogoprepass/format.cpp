// The sized swprintf_s wrapper, instantiated for a fixed-size buffer.
// The compiler's own build uses unsigned short for wide characters.
#include <cstdarg>

extern "C" {
    __declspec(dllimport) int __cdecl vswprintf_s(unsigned short *buffer, size_t count, const unsigned short *format, va_list arg);
}

template <size_t N>
int __cdecl swprintf_s(unsigned short (&buffer)[N], const unsigned short *format, ...)
{
    va_list arg;
    va_start(arg, format);
    int result = vswprintf_s(buffer, N, format, arg);
    va_end(arg);
    return result;
}

// @ 0x10217470 exact
template int __cdecl swprintf_s<31>(unsigned short (&)[31], const unsigned short *, ...);
