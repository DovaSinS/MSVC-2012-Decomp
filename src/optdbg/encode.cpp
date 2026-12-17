#include "optdbg.h"

namespace CodeViewInfo {

// @ 0x101dbd30 layout
unsigned int __fastcall EncodeSignedInt32(int value)
{
    unsigned int u;
    if (value < 0) {
        u = (unsigned int)(-value);
        u <<= 1;
        u |= 1;
    } else {
        u = (unsigned int)value;
        u <<= 1;
    }
    return u;
}

} // namespace CodeViewInfo
