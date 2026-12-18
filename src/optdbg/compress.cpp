// CodeViewInfo::CVCompressData (optdbg.obj).
#include "fleet/optdbg_s038.h"

// @ 0x101db1a0 exact
unsigned CodeViewInfo::CVCompressData(unsigned value, void *out)
{
    unsigned char *p = (unsigned char *)out;
    if (value <= 0x7f) {
        p[0] = (unsigned char)value;
        return 1;
    }
    if (value <= 0x3fff) {
        p[0] = (unsigned char)((value >> 8) | 0x80);
        p[1] = (unsigned char)value;
        return 2;
    }
    if (value <= 0x1fffffff) {
        p[0] = (unsigned char)((value >> 0x18) | 0xc0);
        p[1] = (unsigned char)(value >> 0x10);
        p[2] = (unsigned char)(value >> 8);
        p[3] = (unsigned char)value;
        return 4;
    }
    return (unsigned)-1;
}
