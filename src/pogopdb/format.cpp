#include <cstdarg>

extern "C" __declspec(dllimport) int __cdecl vswprintf_s(unsigned short *buffer, size_t sizeOfBuffer, const unsigned short *format, va_list argptr);

// @ 0x10216490 exact
template <size_t N>
int __fastcall swprintf_s(unsigned short (&buffer)[N], const unsigned short *format, ...)
{
    va_list args;
    va_start(args, format);
    int r = vswprintf_s(buffer, N, format, args);
    va_end(args);
    return r;
}

template int __fastcall swprintf_s<125>(unsigned short (&)[125], const unsigned short *, ...);
