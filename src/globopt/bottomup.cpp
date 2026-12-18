// Bottom-up interface information read by the global optimiser.

class BottomUpInformation {
    unsigned char field_0[0x39];
    unsigned char : 5;
    unsigned char ipHasOnlyCanCseIntrinsics : 1;  // bit 5 of byte 0x39
    unsigned char : 2;
    unsigned char : 1;
    unsigned char ipRecursive : 1;                // bit 1 of byte 0x3a
    unsigned char : 6;
    bool CanReadRealValue();
public:
    bool get_ipRecursive();
    bool get_ipHasOnlyCanCseIntrinsics();
};

// @ 0x101a85f0 exact
bool BottomUpInformation::get_ipRecursive()
{
    if (CanReadRealValue())
        return ipRecursive;
    return 0;
}

// @ 0x10050f10 exact
bool BottomUpInformation::get_ipHasOnlyCanCseIntrinsics()
{
    if (CanReadRealValue())
        return ipHasOnlyCanCseIntrinsics;
    return 0;
}
