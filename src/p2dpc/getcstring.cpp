// build: /GS /EHs-c-
#include "fleet/p2dpc_s016.h"
#include <sstream>

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<7, char> > Str;

extern "C++" void __cdecl TidyStr(Str *s, bool a, bool b);  // ?_Tidy@?$basic_string@...QAEX_NI@Z

struct RealTextBuffer {
    char pad[0x18];
    std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<7, char> > buf;
};

// @ 0x10233c70 open regalloc: the build uses a different stack frame and spills; the original keeps the string at ebp-0x1c
const char *DPCCodeEmitter::TextBuffer::GetCString()
{
    RealTextBuffer *self = (RealTextBuffer *)this;
    Str s = self->buf.str();
    const char *result = s.data();
    if (s.size() < 0x10) {
        TidyStr(&s, 1, 0);
        result = s.data();
    }
    return result;
}
