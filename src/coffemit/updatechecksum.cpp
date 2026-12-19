// build: /Zc:wchar_t-
#include "coffemit.h"

extern __declspec(thread) int tls_58f0;
extern __declspec(thread) tagCOFF_VIRTSECT *tls_58e4;
extern "C" __declspec(dllimport) unsigned __cdecl SigForPbCb(const unsigned char *, unsigned, unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100f6920 forced 0,2,3,4/1
void CoffUpdateChecksum(const unsigned char *data, unsigned length)
{
    if (tls_58f0 != 1)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x79e);
    if (tls_58e4)
        tls_58e4->field_1c = SigForPbCb(data, length, tls_58e4->field_1c);
}
