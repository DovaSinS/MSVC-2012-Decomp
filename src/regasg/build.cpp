// Building the interference graph for the old allocator.
#include "regasg.h"

// @ 0x101e3040 open other: a 952-byte function that builds per-register bit vectors with SbvSetBit,
// FbvSetBit and BvAllocPbv; too many interacting helper calls to reproduce byte-exactly here
void __fastcall RegBuildConflict(tagFUNC *func)
{
}

// @ 0x101e3400 open other: a 1489-byte function with stack realignment that builds the global
// interference graph; too many interacting helper calls to reproduce byte-exactly here
void __fastcall RegBuildGlobalConflict(tagFUNC *func)
{
}
