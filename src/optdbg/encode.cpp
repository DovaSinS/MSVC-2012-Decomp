#include "fleet/optdbg_s039.h"

namespace CodeViewInfo {

// (also written as 0x101dbd30 in src/optdbg/codeview.cpp, exact there; that one counts)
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
