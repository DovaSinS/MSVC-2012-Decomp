// build: /GS
#include "p2dpc.h"
#include "pool.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, size_t, size_t, const char *, va_list);

// @ 0x1022d2c0 exact
void __cdecl DPCCodeEmitter::TextBuffer::Format(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    unsigned size = 0x200;
    char stackBuf[0x208];
    char *buf = stackBuf + 4;
    for (;;) {
        int r = _vsnprintf_s(buf, size, size - 1, fmt, args);
        if (r != -1)
            break;
        size <<= 2;
        buf = (char *)getmem(8, size);
    }
    Append<char *>(buf);
    va_end(args);
}
