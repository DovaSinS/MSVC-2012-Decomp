#include "bottomup.h"

// The compiled setter only sets the bit, regardless of the argument.
// @ 0x101af800 forced 0,2,1
void BottomUpInformation::set_ipRecursive(bool)
{
    if (!CanWriteRealValue())
        return;
    ipRecursive = true;
}
