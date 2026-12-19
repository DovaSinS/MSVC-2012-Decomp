// build: /Oi
// IMetaGetCustomAttributeData from imeta.obj.
#include <string.h>

// @ 0x101eff50 exact
unsigned long IMetaGetCustomAttributeData(char *out, char *data)
{
    char *pData = data;
    // The blob starts with the count 1, then the compressed data length.
    out[0] = 1;
    out[1] = 0;
    unsigned long size = 2;
    if (pData) {
        int len = (int)strlen(pData);
        if (len < 0x80) {
            out[2] = (unsigned char)len;
            size = 3;
        } else if (len < 0x4000) {
            unsigned short v = (unsigned short)(len | 0x8000);
            *(unsigned short *)(out + 2) = (unsigned short)((v << 8) | (v >> 8));
            size = 4;
        } else {
            unsigned long v = len | 0xc0000000;
            *(unsigned long *)(out + 2) = ((v & 0xff) << 24) | ((v & 0xff00) << 8) |
                ((v >> 8) & 0xff00) | (v >> 24);
            size = 6;
        }
        memcpy(out + size, pData, len);
        size += len;
    }
    out[size] = 0;
    out[size + 1] = 0;
    return size + 2;
}
