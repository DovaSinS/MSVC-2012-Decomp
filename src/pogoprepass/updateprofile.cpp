// Update the profile database after optimization.
#include "pogo.h"

#pragma pack(push, 1)

// @ 0x1021a3b0 open
// other: streams rewritten function data and datasets back into the database through
// PogoDbStreamReplace / Append / Truncate and the *Modified* helpers; the exact buffer layout
// and call sequence are not reconstructed here.
void __fastcall PogoPrepUpdateProfile(void)
{
}

#pragma pack(pop)
