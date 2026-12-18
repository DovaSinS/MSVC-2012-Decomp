#include "p2dpc.h"
#include "pool.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, size_t, size_t, const char *, va_list);

// @ 0x10237100 exact
void __cdecl DPCCodeEmitter::SprintfToTmpBuffer(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    for (;;) {
        int r = _vsnprintf_s(tmpBuffer, tmpBufferSize, tmpBufferSize - 1, fmt, args);
        if (r != -1)
            break;
        tmpBufferSize <<= 2;
        tmpBuffer = (char *)getmem(8, tmpBufferSize);
    }
    va_end(args);
}
