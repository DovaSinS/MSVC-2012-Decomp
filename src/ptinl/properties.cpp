#include "bottomup.h"

// @ 0x101812e0 exact
bool BottomUpInformation::get_ipPtlInlineeNoReturn()
{
    if (CanReadRealValue())
        return ipPtlInlineeNoReturn;
    return false;
}
