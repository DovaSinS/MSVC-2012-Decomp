// CORSIG signature element walking in lowerw.obj.
// build: ltcg
#include "fleet/lowerw_s007.h"

// The compressed-integer size helper lives in this translation unit so that the
// whole-program link knows it leaves EDX alone; that keeps the signature pointer
// live in EDX across the call, as in the original.
__declspec(noinline) int __fastcall WvmCorsigCompressedDataSize(unsigned char *p)
{
    unsigned char c = *p;
    if ((signed char)c < 0)
        return ((c & 0xc0) != 0x80) ? 3 : 2;
    return 1;
}

// @ 0x101f2bd0 layout
unsigned char *__fastcall WvmCorsigGetNextElement(unsigned char *p)
{
    int c = *(unsigned char *)p;
    if (c <= 0x19) {
        if ((unsigned)(c - 0x11) <= 6 && c <= 0x13) {
            ++p;
            p += WvmCorsigCompressedDataSize(p);
        } else {
            ++p;
        }
    } else if (c <= 0x1c) {
        ++p;
    } else if (c > 0x20) {
        ++p;
    } else {
        ++p;
        p += WvmCorsigCompressedDataSize(p);
    }
    return p;
}
