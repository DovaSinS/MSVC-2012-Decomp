// Pogo flowgraph probability computation.

#include "fleet/tuple_s080.h"

extern "C" long __cdecl allmul(long, long, long, long);
extern "C" long __cdecl alldiv(long, long, long, long);

// @ 0x10222ce0 open other: 64-bit multiply/divide via allmul/alldiv and the block-walk loop do not match byte-exactly yet
void __fastcall BpComputeFlowgraphPogoProbabilities(tagFUNC *func)
{
    (void)func;
}
