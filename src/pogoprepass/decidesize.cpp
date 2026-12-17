// Decide which functions are compiled for size rather than speed.
#include "pogo.h"

#pragma pack(push, 1)

// @ 0x102189b0 open
// other: iterates the call graph and applies PogoSpeedThreshold / PogoInlineThreshold to choose
// per-function optimization goals; reproducing the exact iteration and threshold arithmetic
// would require more than ten compile-and-compare cycles.
void __fastcall PogoPrepDecideSizeSpeed(void)
{
}

#pragma pack(pop)
