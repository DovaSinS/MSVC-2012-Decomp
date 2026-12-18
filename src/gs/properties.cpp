#include "bottomup.h"

// @ 0x1009b340 exact
unsigned char BottomUpInformation::get_ipParamPtrGSInfoCount()
{
    if (CanReadRealValue())
        return ipParamPtrGSInfoCount;
    return 0;
}

// @ 0x1009a950 exact
tagPARAMPTRGSINFO *BottomUpInformation::get_ipParamPtrGSInfo()
{
    if (CanReadRealValue())
        return ipParamPtrGSInfo;
    return 0;
}

// @ 0x10051a50 exact
unsigned BottomUpInformation::get_ipSecureParamsBv()
{
    if (CanReadRealValue())
        return ipSecureParamsBv;
    return 0;
}

// @ 0x1009b360 exact
tagBV *BottomUpInformation::get_ipReturnedParamsBv()
{
    if (CanReadRealValue())
        return ipReturnedParamsBv;
    return 0;
}
