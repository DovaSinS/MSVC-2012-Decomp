// Template instantiations the compiler emits in this object file.
#include <cstdarg>

extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char *, unsigned, const char *, char *);

// @ 0x1023d950 exact
template <int N>
int __fastcall sprintf_s(char (&dst)[N], const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = vsprintf_s(dst, N, fmt, ap);
    va_end(ap);
    return r;
}

template int __fastcall sprintf_s<1024>(char (&)[1024], const char *, ...);
