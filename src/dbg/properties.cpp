#include "bottomup.h"

// @ 0x101094d0 exact
bool BottomUpInformation::get_ipIsNoReturn()
{
    if (CanReadRealValue())
        return ipIsNoReturn;
    return false;
}
