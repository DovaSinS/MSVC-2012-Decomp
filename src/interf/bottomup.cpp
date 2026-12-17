// Bottom-up interface information: guarded reads and writes of stored flags.
#include "internal.h"

class BottomUpInformation {
    unsigned char field_0[0x39];
    unsigned char byte_39;
    unsigned char byte_3a;
    unsigned char byte_3b;
    bool CanWriteRealValue();                           // private: mangling is AAE, not QAE
    bool CanReadRealValue();
public:
    void set_hasInfiniteLoop(bool value);
    void set_ipIsDeadStoreable(bool value);
    void set_ipPogoWillReturn(bool value);
    bool get_ipPogoWillReturn();
};

// @ 0x101ccff0 exact
void BottomUpInformation::set_hasInfiniteLoop(bool value)
{
    if (CanWriteRealValue())
        byte_3b |= 2;
}

// @ 0x101cd010 exact
void BottomUpInformation::set_ipIsDeadStoreable(bool value)
{
    if (CanWriteRealValue())
        byte_3a |= 4;
}

// @ 0x101cd030 exact
void BottomUpInformation::set_ipPogoWillReturn(bool value)
{
    if (CanWriteRealValue())
        byte_39 |= 0x40;
}

// @ 0x101ccfd0 open regalloc: the build zero-extends the flag and inverts the guard branch; the original keeps it in al
bool BottomUpInformation::get_ipPogoWillReturn()
{
    if (!CanReadRealValue())
        return false;
    unsigned char bit = byte_39 >> 6;
    return bit & 1;
}
