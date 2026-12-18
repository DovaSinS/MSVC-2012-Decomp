class BottomUpInformation {
    char field_0[0x3a];
    unsigned char flags_3a;
    bool CanWriteRealValue();
public:
    void set_hasNoIEEE(bool value);
};

// Only `true` is ever passed, and the code sets the flag without reading the argument.
// @ 0x1004f660 exact
void BottomUpInformation::set_hasNoIEEE(bool)
{
    if (CanWriteRealValue())
        flags_3a |= 0x80;
}
