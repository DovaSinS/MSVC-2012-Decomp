// Bottom-up interface flags for floating point.
class BottomUpInformation {
    unsigned char field_0[0x39];
    unsigned char ipNoUnknownKills : 1;
    unsigned char ipNoUnknownRefs : 1;
    unsigned char ipSafeGlobalNotKilled : 1;
    unsigned char ipSafeGlobalNotRefd : 1;
    unsigned char : 1;
    unsigned char ipHasOnlyCanCseIntrinsics : 1;
    unsigned char ipPogoWillReturn : 1;
    unsigned char ipNoGlobalStateMods : 1;
    unsigned char ipNoGlobalStateRefs : 1;
    unsigned char : 1;
    unsigned char ipIsDeadStoreable : 1;
    unsigned char : 1;
    unsigned char ipIsNoThrow : 1;
    unsigned char : 3;
    unsigned char hasNoFloat : 1;              // 0x3b bit 0
    unsigned char hasInfiniteLoop : 1;         // 0x3b bit 1
    unsigned char : 6;
    bool CanWriteRealValue();
public:
    void set_hasNoFloat(bool value);
};

// @ 0x1004f530 exact
void BottomUpInformation::set_hasNoFloat(bool value)
{
    if (CanWriteRealValue())
        hasNoFloat = value;
}
