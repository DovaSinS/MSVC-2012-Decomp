// Building address tuples.
#include "fleet/tuple_s087.h"

void __fastcall BuildAddr(Tuple *, Tuple *, Tuple *, __int64, Tuple *(__fastcall *)(Tuple *, Tuple *, Tuple *));

// @ 0x10240e40 exact
void __fastcall AddrTryToBuildAddr(Tuple *t)
{
    BuildAddr(t, t, 0, 0, 0);
}
