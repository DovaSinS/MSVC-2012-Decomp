#include "bottomup.h"

// @ 0x1016d5d0 exact
tagBV *BottomUpInformation::get_ipKilledRegsBv()
{
    if (CanReadRealValue())
        return ipKilledRegsBv;
    return 0;
}

// The compiled setter only sets the bit, regardless of the argument.
// @ 0x101afc90 exact
void BottomUpInformation::set_ipIsNoReturn(bool)
{
    if (CanWriteRealValue())
        ipIsNoReturn = true;
}
