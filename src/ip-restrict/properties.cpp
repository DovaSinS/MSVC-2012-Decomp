#include "bottomup.h"

// @ 0x101036d0 exact
bool BottomUpInformation::get_ipIsRestrict()
{
    if (CanReadRealValue())
        return ipIsRestrict;
    return false;
}

// @ 0x101afc20 exact
void BottomUpInformation::set_ipIsRestrict(bool value)
{
    if (CanWriteRealValue())
        ipIsRestrict = value;
}
