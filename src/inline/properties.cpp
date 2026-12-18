#include "bottomup.h"

// @ 0x10050f50 exact
tagBV *BottomUpInformation::get_ipKillDerefParamsBv()
{
    if (CanReadRealValue())
        return ipKillDerefParamsBv;
    return 0;
}

// @ 0x10109430 exact
tagBV *BottomUpInformation::get_ipRefDerefParamsBv()
{
    if (CanReadRealValue())
        return ipRefDerefParamsBv;
    return 0;
}
