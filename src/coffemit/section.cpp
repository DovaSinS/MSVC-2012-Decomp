// Patching bytes in the current COFF section (coffemit.obj).
#include "coffemit.h"

struct TlsState { char pad[0x58f0]; int flag; };
extern __declspec(thread) TlsState tls_58f0;

void __fastcall CoffUpdateChecksum(const unsigned char* pb, unsigned cb);
void __fastcall IfilePatchNbytes(char* data, unsigned a, unsigned b);

// @ 0x101b6a10 open regalloc: the original reuses ecx and edx across the CoffUpdateChecksum call
void __fastcall SectionPatchNbytes(char* data, unsigned a, unsigned)
{
    if (tls_58f0.flag)
        CoffUpdateChecksum((const unsigned char*)data, 3);
    IfilePatchNbytes(data, 3, (unsigned)data);
}
