// Small COFF writers. This file opts into /O2: the length argument of SectionPutNbytes is a mov, not a push/pop.
// build: /O2
#include "coffemit.h"

void SectionPutNbytes(const char* buf, unsigned len);

// Disabling global optimisation keeps the call instead of turning it into a tail jump.
#pragma optimize("g", off)
// @ 0x101b6880 exact
void __cdecl CoffWriteLong(unsigned long x)
{
    SectionPutNbytes((const char*)&x, 4);
}
#pragma optimize("", on)
