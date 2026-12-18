// COFF object file naming. The whole-program link is needed to call the CRT import directly.
// build: ltcg
#include <string.h>
#include "coffemit.h"

// @ 0x101b65c0 exact
void __fastcall CoffGetFileName(void* a, char* dest, unsigned size)
{
    strcpy_s(dest, size, ((CoffHdr**)((char*)a+0xc))[0]->name);
}
