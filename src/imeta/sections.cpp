#include "imeta_scope.h"

struct COR_ILMETHOD_SECT {
    unsigned char data[4];
    unsigned __thiscall DataSize() const;
};

// @ 0x101ee250 exact
unsigned __thiscall COR_ILMETHOD_SECT::DataSize() const
{
    unsigned char cl = data[0];
    if ((cl & 0x3f) == 1) {
        if (cl & 0x40) {
            unsigned v = data[3]; v <<= 8; v |= data[2]; v <<= 8; v |= data[1];
            return (v / 0x18 - 1) * 0x18 + 0x1c;
        }
        return ((unsigned)data[1] / 0xc - 1) * 0xc + 0x10;
    }
    if (cl & 0x40) {
        unsigned v = data[3]; v <<= 8; v |= data[2]; v <<= 8; v |= data[1];
        return v;
    }
    return data[1];
}
