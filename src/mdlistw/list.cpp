// The walk over the symbols that are going to be emitted.
#include "fleet/mdlistw_s058.h"

// @ 0x101f42e0 exact
void __fastcall LiMdWvmListSymbols()
{
    ModWalkToBeEmittedSyms(WvmMdPrintPublic);
    ModWalkToBeEmittedSyms(WvmMdPrintUninit);
    ModWalkToBeEmittedSyms(LiMarkSymListed);
}
