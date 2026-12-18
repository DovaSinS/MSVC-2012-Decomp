#include "pogopdb.h"

// @ 0x10216580 exact
void __fastcall PogoDbFatal()
{
    if (PogoDbGetLastError() == 0x10)
        fatal(0x12d, PogoPGDName.value);
    fatal(0x12c, PogoPGDName.value, PogoDbGetErrorText(PogoDbGetLastError()));
}
