// Display information about an exception.
#include <cstring>

struct _EXCEPTION_POINTERS;
void __fastcall GetDllName(_EXCEPTION_POINTERS *, unsigned short *);
void __cdecl fatalnoexit(int);
extern char g_100287c0;

// @ 0x101d43f0 open other: switch over exception codes with fatalnoexit calls; source shape not recovered
void __fastcall DisplayExceptionInformation(unsigned long code, _EXCEPTION_POINTERS *ep)
{
    unsigned short name[0x104];
    memset(name, 0, sizeof(name));
    GetDllName(ep, name);
    fatalnoexit(0x15f);
}
