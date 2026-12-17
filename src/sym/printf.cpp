// The secure CRT snprintf template, instantiated with a fixed buffer size.
#include <cstdarg>

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, size_t, size_t, const char *, va_list);

// @ 0x101e6700 exact
int __cdecl sub_101e6700(char *buffer, size_t count, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    return _vsnprintf_s(buffer, 0x1037, count, format, args);
}
